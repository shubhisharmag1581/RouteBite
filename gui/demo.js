/*
====================================================
ROUTEBITE PRESENTATION DEMO DATA
====================================================
*/


function loadDemoScenario()
{
    /*
        Reset existing GUI data first.
    */

    orders.length = 0;
    restaurants.length = 0;
    riders.length = 0;


    /* =========================================
       RESTAURANTS
       ========================================= */

    restaurants.push(
        {
            id: 1,
            name: "PIZZA HUB",
            node: 0,
            activeOrders: 0
        },

        {
            id: 2,
            name: "BURGER POINT",
            node: 3,
            activeOrders: 0
        },

        {
            id: 3,
            name: "MAGGI POINT",
            node: 6,
            activeOrders: 0
        }
    );


    /* =========================================
       RIDERS
       ========================================= */

    riders.push(
        {
            id: 201,
            name: "AMAN",
            node: 1,
            capacity: 2,
            currentOrders: 0,
            available: true
        },

        {
            id: 202,
            name: "RIYA",
            node: 4,
            capacity: 3,
            currentOrders: 0,
            available: true
        },

        {
            id: 203,
            name: "ARJUN",
            node: 0,
            capacity: 2,
            currentOrders: 0,
            available: true
        },

        {
            id: 204,
            name: "NEHA",
            node: 6,
            capacity: 2,
            currentOrders: 0,
            available: true
        }
    );


    /* =========================================
       ORDERS
       ========================================= */

    orders.push(
        {
            id: 105,
            customer: "Shubhi",
            restaurantId: 1,
            destination: 7,
            preparationTime: 12,
            priority: 1,
            status: "Waiting",
            rider: null
        },

        {
            id: 101,
            customer: "Rahul",
            restaurantId: 2,
            destination: 6,
            preparationTime: 8,
            priority: 0,
            status: "Waiting",
            rider: null
        },

        {
            id: 103,
            customer: "Aanya",
            restaurantId: 1,
            destination: 5,
            preparationTime: 15,
            priority: 1,
            status: "Waiting",
            rider: null
        },

        {
            id: 106,
            customer: "Karan",
            restaurantId: 3,
            destination: 2,
            preparationTime: 10,
            priority: 0,
            status: "Waiting",
            rider: null
        },

        {
            id: 108,
            customer: "Meera",
            restaurantId: 2,
            destination: 7,
            preparationTime: 7,
            priority: 1,
            status: "Waiting",
            rider: null
        },

        {
            id: 110,
            customer: "Dev",
            restaurantId: 3,
            destination: 0,
            preparationTime: 11,
            priority: 0,
            status: "Waiting",
            rider: null
        }
    );


    /*
        Restore city network too.
    */

    roads =
        JSON.parse(
            JSON.stringify(
                originalRoads
            )
        );


    blockedRoads.length = 0;


    /*
        Refresh all GUI components.
    */

    renderOrders();

    renderRestaurants();

    renderRiders();

    updateDashboard();

    updateDispatchOrders();

    drawRoadNetwork();


    toast(
        "Demo scenario loaded successfully."
    );


    showDemoMessage();
}


/* =========================================
   DEMO CONFIRMATION
   ========================================= */

function showDemoMessage()
{
    const existing =
        document.getElementById(
            "demo-ready-message"
        );


    if (existing)
    {
        existing.remove();
    }


    const message =
        document.createElement(
            "div"
        );


    message.id =
        "demo-ready-message";


    message.style.marginTop =
        "18px";


    message.style.padding =
        "16px";


    message.style.borderRadius =
        "10px";


    message.style.background =
        "#0e2a21";


    message.style.border =
        "1px solid #18563e";


    message.style.color =
        "#35d07f";


    message.innerHTML = `

        <strong>
            ✓ PRESENTATION SCENARIO READY
        </strong>

        <br><br>

        6 Orders loaded

        <br>

        3 Restaurants loaded

        <br>

        4 Riders loaded

        <br>

        City network initialized

        <br>

        C17 backend ready

    `;


    const dashboard =
        document.getElementById(
            "dashboard"
        );


    const hero =
        dashboard.querySelector(
            ".hero"
        );


    hero.insertAdjacentElement(
        "afterend",
        message
    );
}


/*
====================================================
CREATE DEMO BUTTON
====================================================
*/

function createDemoButton()
{
    const hero =
        document.querySelector(
            "#dashboard .hero"
        );


    if (!hero)
        return;


    const existing =
        document.getElementById(
            "load-demo-button"
        );


    if (existing)
        return;


    const button =
        document.createElement(
            "button"
        );


    button.id =
        "load-demo-button";


    button.className =
        "secondary-btn";


    button.textContent =
        "Load Presentation Demo";


    button.style.marginLeft =
        "10px";


    button.addEventListener(
        "click",
        loadDemoScenario
    );


    const primaryButton =
        hero.querySelector(
            ".primary-btn"
        );


    if (primaryButton)
    {
        primaryButton.insertAdjacentElement(
            "afterend",
            button
        );
    }
}


createDemoButton();