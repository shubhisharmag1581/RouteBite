/*
====================================================
ROUTEBITE C17 BACKEND CONNECTOR
====================================================
*/


const ROUTEBITE_API =
    "/api";


/* ================================================
   STATUS
   ================================================ */

async function checkBackendStatus()
{
    try
    {
        const response =
            await fetch(
                `${ROUTEBITE_API}/status`
            );


        const data =
            await response.json();


        return (
            data.success === true
        );
    }
    catch (error)
    {
        console.error(
            error
        );


        return false;
    }
}


/* ================================================
   C ROUTE
   ================================================ */

async function getCRoute(
    source,
    destination)
{
    try
    {
        const response =
            await fetch(
                `${ROUTEBITE_API}/route?source=${source}&destination=${destination}`
            );


        return await response.json();
    }
    catch (error)
    {
        return {
            success: false,
            error:
                "Unable to contact C backend."
        };
    }
}


/* ================================================
   C SMART DISPATCH
   ================================================ */

async function getCDispatch(
    order,
    restaurant,
    riders)
{
    try
    {
        const response =
            await fetch(
                `${ROUTEBITE_API}/dispatch`,
                {
                    method:
                        "POST",

                    headers:
                    {
                        "Content-Type":
                            "application/json"
                    },

                    body:
                        JSON.stringify(
                            {
                                orderId:
                                    order.id,

                                restaurantNode:
                                    restaurant.node,

                                destination:
                                    order.destination,

                                riders:
                                    riders
                            }
                        )
                }
            );


        return await response.json();
    }
    catch (error)
    {
        return {
            success: false,
            error:
                "Unable to contact C dispatch backend."
        };
    }
}


/* ================================================
   C-BACKED ROUTE BUTTON
   ================================================ */

async function calculateRoute()
{
    const sourceInput =
        document.getElementById(
            "route-source"
        );


    const destinationInput =
        document.getElementById(
            "route-destination"
        );


    const resultBox =
        document.getElementById(
            "route-result"
        );


    if (
        sourceInput.value === "" ||
        destinationInput.value === ""
    )
    {
        toast(
            "Enter source and destination."
        );

        return;
    }


    const source =
        Number(
            sourceInput.value
        );


    const destination =
        Number(
            destinationInput.value
        );


    if (
        source < 0 ||
        source > 7 ||
        destination < 0 ||
        destination > 7
    )
    {
        toast(
            "Nodes must be between 0 and 7."
        );

        return;
    }


    resultBox.innerHTML = `

        <strong>
            Contacting C17 backend...
        </strong>

    `;


    const result =
        await getCRoute(
            source,
            destination
        );


    if (!result.success)
    {
        resultBox.innerHTML = `

            <strong>
                Route unavailable
            </strong>

            <br>

            ${result.error}

        `;

        return;
    }


    resultBox.innerHTML = `

        <div style="
            color:#35d07f;
            font-weight:700;
            margin-bottom:12px;
        ">

            ✓ COMPUTED BY C17 BACKEND

        </div>


        <strong>
            Optimal Route
        </strong>

        <br><br>


        ${result.path.join(" → ")}


        <br><br>


        Distance:
        <strong>
            ${result.distance} km
        </strong>

        <br>


        Algorithm:
        <strong>
            ${result.algorithm}
        </strong>

        <br>


        Backend:
        <strong>
            ${result.backend}
        </strong>

    `;


    toast(
        "C backend route completed."
    );
}


/* ================================================
   C-BACKED SMART DISPATCH
   ================================================ */

async function simulateDispatch()
{
    const select =
        document.getElementById(
            "dispatch-order"
        );


    const resultBox =
        document.getElementById(
            "dispatch-result"
        );


    const orderId =
        Number(
            select.value
        );


    const order =
        orders.find(
            item =>
                item.id ===
                orderId
        );


    if (!order)
    {
        toast(
            "Select a waiting order."
        );

        return;
    }


    const restaurant =
        restaurants.find(
            item =>
                item.id ===
                order.restaurantId
        );


    if (!restaurant)
    {
        toast(
            "Restaurant not found."
        );

        return;
    }


    const availableRiders =
        riders.filter(
            rider =>
                rider.available &&
                rider.currentOrders <
                rider.capacity
        );


    if (
        availableRiders.length === 0
    )
    {
        toast(
            "No available riders."
        );

        return;
    }


    resultBox.classList.remove(
        "hidden"
    );


    resultBox.innerHTML = `

        <strong>
            Contacting C17 Smart Dispatch...
        </strong>

    `;


    const result =
        await getCDispatch(
            order,
            restaurant,
            availableRiders
        );


    if (!result.success)
    {
        resultBox.innerHTML = `

            <strong>
                Dispatch Failed
            </strong>

            <br><br>

            ${result.error}

        `;


        return;
    }


    const rider =
        riders.find(
            item =>
                item.id ===
                result.riderId
        );


    if (!rider)
    {
        resultBox.innerHTML = `

            Rider returned by
            C backend was not found
            in GUI state.

        `;

        return;
    }


    /* Update GUI state only after
       C backend approves dispatch. */

    order.status =
        "Assigned";


    order.rider =
        rider.id;


    rider.currentOrders++;


    if (
        rider.currentOrders >=
        rider.capacity
    )
    {
        rider.available =
            false;
    }


    restaurant.activeOrders++;


    resultBox.innerHTML = `

        <div style="
            color:#35d07f;
            font-weight:700;
            margin-bottom:14px;
        ">

            ✓ ASSIGNMENT COMPUTED BY C17 BACKEND

        </div>


        <h3>
            Smart Dispatch Confirmed
        </h3>


        <br>


        Order:
        <strong>
            #${order.id}
        </strong>

        <br>


        Customer:
        <strong>
            ${order.customer}
        </strong>

        <br>


        Restaurant:
        <strong>
            ${restaurant.name}
        </strong>

        <br>


        Selected Rider:
        <strong>
            ${result.riderName}
            (#${result.riderId})
        </strong>


        <br><br>


        <strong>
            PICKUP ROUTE
        </strong>

        <br>

        ${result.pickupPath.join(" → ")}

        <br>

        ${result.pickupDistance} km


        <br><br>


        <strong>
            DELIVERY ROUTE
        </strong>

        <br>

        ${result.deliveryPath.join(" → ")}

        <br>

        ${result.deliveryDistance} km


        <br><br>


        Total Travel Distance:

        <strong>
            ${result.totalDistance} km
        </strong>


        <br><br>


        Rider Selection:

        <strong>
            ${result.selection}
        </strong>


        <br>


        Routing Algorithm:

        <strong>
            ${result.algorithm}
        </strong>


        <br>


        Backend:

        <strong>
            ${result.backend}
        </strong>

    `;


    renderOrders();

    renderRiders();

    renderRestaurants();

    updateDashboard();

    updateDispatchOrders();


    toast(
        "C17 Smart Dispatch completed."
    );
}


/* ================================================
   BACKEND CONNECTION DISPLAY
   ================================================ */

async function initializeBackendConnection()
{
    const online =
        await checkBackendStatus();


    const statusElements =
        document.querySelectorAll(
            ".system-status"
        );


    statusElements.forEach(
        element =>
        {
            if (online)
            {
                element.innerHTML = `

                    <span
                        class="status-dot">
                    </span>

                    C17 BACKEND ONLINE

                `;


                element.style.color =
                    "";
            }
            else
            {
                element.innerHTML = `

                    BACKEND OFFLINE

                `;


                element.style.color =
                    "#ff5263";
            }
        }
    );


    const footer =
        document.querySelector(
            ".sidebar-footer"
        );


    if (footer)
    {
        if (online)
        {
            footer.innerHTML = `

                <span
                    class="status-dot">
                </span>

                C17 Backend Connected

            `;
        }
        else
        {
            footer.innerHTML = `

                Backend Offline

            `;
        }
    }
}


/* ================================================
   START
   ================================================ */

initializeBackendConnection();