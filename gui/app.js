/* ========================================
   ROUTEBITE GUI STATE
   ======================================== */

let orders = [];

let restaurants = [];

let riders = [];

let blockedRoads = [];


/* ========================================
   ROAD NETWORK
   Same network as C backend
   ======================================== */

const originalRoads = [

    [0, 1, 4],
    [0, 2, 3],
    [1, 2, 2],
    [1, 3, 5],
    [2, 3, 3],
    [2, 4, 6],
    [3, 4, 1],
    [3, 5, 4],
    [4, 6, 5],
    [5, 6, 2],
    [5, 7, 6],
    [6, 7, 3]

];

let roads =
    JSON.parse(
        JSON.stringify(originalRoads)
    );


/* ========================================
   NAVIGATION
   ======================================== */

function showPage(pageId, button) {

    document
        .querySelectorAll(".page")
        .forEach(page => {

            page.classList.remove(
                "active-page"
            );

        });


    document
        .getElementById(pageId)
        .classList.add(
            "active-page"
        );


    document
        .querySelectorAll(".nav-item")
        .forEach(item => {

            item.classList.remove(
                "active"
            );

        });


    if (button) {

        button.classList.add(
            "active"
        );

    }


    const titles = {

        dashboard:
            "Dashboard",

        orders:
            "Order Management",

        resources:
            "Delivery Resources",

        dispatch:
            "Smart Dispatch",

        network:
            "Live Delivery Network",

        algorithms:
            "Algorithm Lab",

        analytics:
            "Performance Analytics"

    };


    document.getElementById(
        "page-title"
    ).textContent =
        titles[pageId];


    if (pageId === "network") {

        setTimeout(
            drawRoadNetwork,
            50
        );

    }

}


function openDispatch() {

    const button =
        document.querySelectorAll(
            ".nav-item"
        )[3];


    showPage(
        "dispatch",
        button
    );

}


/* ========================================
   TOAST
   ======================================== */

function toast(message) {

    const element =
        document.getElementById(
            "toast"
        );


    element.textContent =
        message;


    element.classList.add(
        "show"
    );


    setTimeout(() => {

        element.classList.remove(
            "show"
        );

    }, 2500);

}


/* ========================================
   ORDERS
   ======================================== */

function showOrderForm() {

    document
        .getElementById(
            "order-form"
        )
        .classList
        .toggle(
            "hidden"
        );

}


function addOrderGUI() {

    const id =
        Number(
            document.getElementById(
                "order-id"
            ).value
        );


    const customer =
        document.getElementById(
            "customer-name"
        ).value.trim();


    const restaurantId =
        Number(
            document.getElementById(
                "order-restaurant"
            ).value
        );


    const destination =
        Number(
            document.getElementById(
                "destination"
            ).value
        );


    const preparationTime =
        Number(
            document.getElementById(
                "prep-time"
            ).value
        );


    const priority =
        Number(
            document.getElementById(
                "priority"
            ).value
        );


    if (
        !id ||
        !customer ||
        destination < 0 ||
        destination > 7
    ) {

        toast(
            "Please enter valid order details."
        );

        return;

    }


    if (
        orders.some(
            order =>
                order.id === id
        )
    ) {

        toast(
            "Order ID already exists."
        );

        return;

    }


    orders.push({

        id,

        customer,

        restaurantId,

        destination,

        preparationTime,

        priority,

        status:
            "Waiting",

        rider:
            null

    });


    renderOrders();

    updateDashboard();

    updateDispatchOrders();


    toast(
        "Order added successfully."
    );


    document
        .getElementById(
            "order-form"
        )
        .classList.add(
            "hidden"
        );

}


/* ========================================
   RENDER ORDERS
   ======================================== */

function renderOrders() {

    const table =
        document.getElementById(
            "orders-table"
        );


    if (orders.length === 0) {

        table.innerHTML = `

            <tr>

                <td
                    colspan="7"
                    class="empty">

                    No orders added yet.

                </td>

            </tr>

        `;

        return;

    }


    table.innerHTML =
        orders
        .map(order => `

            <tr>

                <td>
                    #${order.id}
                </td>

                <td>
                    ${order.customer}
                </td>

                <td>
                    ${order.restaurantId}
                </td>

                <td>
                    Node ${order.destination}
                </td>

                <td>
                    ${order.preparationTime} min
                </td>

                <td>

                    ${
                        order.priority
                        ? "HIGH"
                        : "NORMAL"
                    }

                </td>

                <td>
                    ${order.status}
                </td>

            </tr>

        `)
        .join("");

}


/* ========================================
   RESTAURANTS
   ======================================== */

function addRestaurantGUI() {

    const id =
        Number(
            document.getElementById(
                "restaurant-id"
            ).value
        );


    const name =
        document.getElementById(
            "restaurant-name"
        ).value.trim();


    const node =
        Number(
            document.getElementById(
                "restaurant-node"
            ).value
        );


    if (
        !id ||
        !name ||
        node < 0 ||
        node > 7
    ) {

        toast(
            "Invalid restaurant details."
        );

        return;

    }


    restaurants.push({

        id,

        name,

        node,

        activeOrders: 0

    });


    renderRestaurants();

    updateDashboard();


    toast(
        "Restaurant added."
    );

}


/* ========================================
   RIDERS
   ======================================== */

function addRiderGUI() {

    const id =
        Number(
            document.getElementById(
                "rider-id"
            ).value
        );


    const name =
        document.getElementById(
            "rider-name"
        ).value.trim();


    const node =
        Number(
            document.getElementById(
                "rider-node"
            ).value
        );


    const capacity =
        Number(
            document.getElementById(
                "rider-capacity"
            ).value
        );


    if (
        !id ||
        !name ||
        !capacity ||
        node < 0 ||
        node > 7
    ) {

        toast(
            "Invalid rider details."
        );

        return;

    }


    riders.push({

        id,

        name,

        node,

        capacity,

        currentOrders: 0,

        available: true

    });


    renderRiders();

    updateDashboard();


    toast(
        "Rider added."
    );

}


/* ========================================
   RESOURCE RENDERING
   ======================================== */

function renderRestaurants() {

    const list =
        document.getElementById(
            "restaurant-list"
        );


    if (
        restaurants.length === 0
    ) {

        list.innerHTML =
            `<p class="empty">
                No restaurants.
             </p>`;

        return;

    }


    list.innerHTML =
        restaurants
        .map(item => `

            <div class="resource-card">

                <strong>
                    ${item.name}
                </strong>

                <span>

                    ID ${item.id}
                    • Node ${item.node}
                    • ${item.activeOrders}
                      active orders

                </span>

            </div>

        `)
        .join("");

}


function renderRiders() {

    const list =
        document.getElementById(
            "rider-list"
        );


    if (
        riders.length === 0
    ) {

        list.innerHTML =
            `<p class="empty">
                No riders.
             </p>`;

        return;

    }


    list.innerHTML =
        riders
        .map(item => `

            <div class="resource-card">

                <strong>
                    ${item.name}
                </strong>

                <span>

                    ID ${item.id}
                    • Node ${item.node}
                    • Load
                      ${item.currentOrders}/
                      ${item.capacity}

                </span>

            </div>

        `)
        .join("");

}


/* ========================================
   DASHBOARD
   ======================================== */

function updateDashboard() {

    document.getElementById(
        "total-orders"
    ).textContent =
        orders.length;


    document.getElementById(
        "restaurant-count"
    ).textContent =
        restaurants.length;


    document.getElementById(
        "active-riders"
    ).textContent =
        riders.filter(
            rider =>
                rider.available
        ).length;


    document.getElementById(
        "active-deliveries"
    ).textContent =
        orders.filter(
            order =>
                order.status ===
                "Assigned"
        ).length;

}


/* ========================================
   DISPATCH
   ======================================== */

function updateDispatchOrders() {

    const select =
        document.getElementById(
            "dispatch-order"
        );


    const waitingOrders =
        orders.filter(
            order =>
                order.status ===
                "Waiting"
        );


    if (
        waitingOrders.length === 0
    ) {

        select.innerHTML = `

            <option value="">
                No waiting orders
            </option>

        `;

        return;

    }


    select.innerHTML =
        waitingOrders
        .map(order => `

            <option value="${order.id}">

                #${order.id}
                - ${order.customer}

            </option>

        `)
        .join("");

}


function simulateDispatch() {

    const orderId =
        Number(
            document.getElementById(
                "dispatch-order"
            ).value
        );


    const order =
        orders.find(
            item =>
                item.id === orderId
        );


    if (!order) {

        toast(
            "Select an order first."
        );

        return;

    }


    const restaurant =
        restaurants.find(
            item =>
                item.id ===
                order.restaurantId
        );


    if (!restaurant) {

        toast(
            "Restaurant not found."
        );

        return;

    }


    const rider =
        riders.find(
            item =>
                item.available &&
                item.currentOrders <
                item.capacity
        );


    if (!rider) {

        toast(
            "No available riders."
        );

        return;

    }


    const pickupRoute =
        shortestPath(
            rider.node,
            restaurant.node
        );


    const deliveryRoute =
        shortestPath(
            restaurant.node,
            order.destination
        );


    if (
        !pickupRoute ||
        !deliveryRoute
    ) {

        toast(
            "Delivery route unavailable."
        );

        return;

    }


    order.status =
        "Assigned";

    order.rider =
        rider.id;


    rider.currentOrders++;


    if (
        rider.currentOrders >=
        rider.capacity
    ) {

        rider.available =
            false;

    }


    restaurant.activeOrders++;


    const result =
        document.getElementById(
            "dispatch-result"
        );


    result.classList.remove(
        "hidden"
    );


    result.innerHTML = `

        <h3>
            Dispatch Confirmed
        </h3>

        <strong>
            Order #${order.id}
        </strong>

        <br>

        Customer:
        ${order.customer}

        <br>

        Restaurant:
        ${restaurant.name}

        <br>

        Rider:
        ${rider.name}

        <br><br>

        <strong>
            Rider → Restaurant
        </strong>

        <br>

        ${pickupRoute.path.join(" → ")}

        (${pickupRoute.distance} km)

        <br><br>

        <strong>
            Restaurant → Customer
        </strong>

        <br>

        ${deliveryRoute.path.join(" → ")}

        (${deliveryRoute.distance} km)

        <br><br>

        Algorithm:
        <strong>Dijkstra</strong>

    `;


    renderOrders();

    renderRiders();

    renderRestaurants();

    updateDashboard();

    updateDispatchOrders();


    toast(
        "Smart dispatch completed."
    );

}


/* ========================================
   DIJKSTRA IN GUI
   Mirrors C implementation for
   visualization only.
   ======================================== */

function shortestPath(
    source,
    destination
) {

    const nodeCount = 8;

    const INF =
        Number.MAX_SAFE_INTEGER;


    const distance =
        Array(nodeCount)
        .fill(INF);


    const visited =
        Array(nodeCount)
        .fill(false);


    const parent =
        Array(nodeCount)
        .fill(-1);


    distance[source] = 0;


    for (
        let count = 0;
        count < nodeCount - 1;
        count++
    ) {

        let current = -1;

        let minimum = INF;


        for (
            let i = 0;
            i < nodeCount;
            i++
        ) {

            if (
                !visited[i] &&
                distance[i] <
                minimum
            ) {

                minimum =
                    distance[i];

                current = i;

            }

        }


        if (current === -1)
            break;


        visited[current] =
            true;


        roads.forEach(
            ([a, b, weight]) => {

                let neighbour = null;


                if (a === current)
                    neighbour = b;

                else if (b === current)
                    neighbour = a;


                if (
                    neighbour !== null &&
                    !visited[neighbour] &&
                    distance[current] +
                    weight <
                    distance[neighbour]
                ) {

                    distance[neighbour] =
                        distance[current] +
                        weight;


                    parent[neighbour] =
                        current;

                }

            }
        );

    }


    if (
        distance[destination] === INF
    ) {

        return null;

    }


    let path = [];

    let current =
        destination;


    while (current !== -1) {

        path.unshift(
            current
        );


        current =
            parent[current];

    }


    return {

        distance:
            distance[destination],

        path

    };

}


/* ========================================
   ROUTE CONTROLS
   ======================================== */

function calculateRoute() {

    const source =
        Number(
            document.getElementById(
                "route-source"
            ).value
        );


    const destination =
        Number(
            document.getElementById(
                "route-destination"
            ).value
        );


    if (
        source < 0 ||
        source > 7 ||
        destination < 0 ||
        destination > 7
    ) {

        toast(
            "Nodes must be between 0 and 7."
        );

        return;

    }


    const result =
        shortestPath(
            source,
            destination
        );


    const box =
        document.getElementById(
            "route-result"
        );


    if (!result) {

        box.innerHTML =
            "No route available.";

        return;

    }


    box.innerHTML = `

        <strong>
            Optimal Route
        </strong>

        <br>

        ${result.path.join(" → ")}

        <br>

        Distance:
        ${result.distance} km

        <br>

        Algorithm:
        Dijkstra

    `;

}


/* ========================================
   ROAD DISRUPTION
   ======================================== */

function blockRoadGUI() {

    const a =
        Number(
            document.getElementById(
                "block-a"
            ).value
        );


    const b =
        Number(
            document.getElementById(
                "block-b"
            ).value
        );


    const index =
        roads.findIndex(
            road =>

                (
                    road[0] === a &&
                    road[1] === b
                )

                ||

                (
                    road[0] === b &&
                    road[1] === a
                )

        );


    if (index === -1) {

        toast(
            "That road does not exist."
        );

        return;

    }


    blockedRoads.push(
        roads[index]
    );


    roads.splice(
        index,
        1
    );


    drawRoadNetwork();


    toast(
        `Road ${a} ↔ ${b} blocked`
    );

}


function restoreRoadGUI() {

    roads =
        JSON.parse(
            JSON.stringify(
                originalRoads
            )
        );


    blockedRoads = [];


    drawRoadNetwork();


    toast(
        "All roads restored."
    );

}


/* ========================================
   DRAW NETWORK
   ======================================== */

function drawRoadNetwork() {

    const svg =
        document.getElementById(
            "road-svg"
        );


    if (!svg)
        return;


    const positions = {

        0: [70, 200],
        1: [180, 80],
        2: [200, 300],
        3: [340, 170],
        4: [450, 70],
        5: [470, 290],
        6: [590, 180],
        7: [670, 90]

    };


    svg.innerHTML =
        roads
        .map(
            ([a, b, weight]) => {

                const [x1, y1] =
                    positions[a];

                const [x2, y2] =
                    positions[b];


                return `

                    <line
                        x1="${x1}"
                        y1="${y1}"
                        x2="${x2}"
                        y2="${y2}"

                        stroke="#3b526f"
                        stroke-width="3"
                    />

                    <text
                        x="${(x1+x2)/2}"
                        y="${(y1+y2)/2}"

                        fill="#8fa4bf"
                        font-size="13">

                        ${weight}

                    </text>

                `;

            }
        )
        .join("");

}


/* ========================================
   ALGORITHM LAB CARDS
   ======================================== */

const algorithms = [

    ["Merge Sort",
     "Divide & Conquer",
     "O(n log n)"],

    ["Quick Sort",
     "Divide & Conquer",
     "O(n log n) average"],

    ["Binary Search",
     "Searching",
     "O(log n)"],

    ["Dijkstra",
     "Greedy",
     "O(V²)"],

    ["Bellman-Ford",
     "Dynamic Programming",
     "O(VE)"],

    ["Floyd-Warshall",
     "Dynamic Programming",
     "O(V³)"],

    ["Prim",
     "Greedy / Graph",
     "O(V²)"],

    ["Kruskal",
     "Greedy / Graph",
     "MST"],

    ["0/1 Knapsack",
     "Dynamic Programming",
     "O(nW)"],

    ["TSP",
     "Optimization",
     "Exponential"],

    ["N-Queens",
     "Backtracking",
     "Exponential"],

    ["Ford-Fulkerson",
     "Network Flow",
     "Max Flow"],

    ["KMP",
     "String Matching",
     "O(n+m)"],

    ["Rabin-Karp",
     "String Matching",
     "Average O(n+m)"],

    ["Huffman Coding",
     "Greedy",
     "Compression"],

    ["Chinese Remainder",
     "Number Theory",
     "CRT"]

];


function renderAlgorithms() {

    const grid =
        document.getElementById(
            "algorithm-grid"
        );


    grid.innerHTML =
        algorithms
        .map(item => `

            <div class="algorithm-card">

                <span>
                    ${item[1]}
                </span>

                <h3>
                    ${item[0]}
                </h3>

                <p>
                    Complexity:
                    ${item[2]}
                </p>

                <p>
                    Implemented in
                    RouteBite's C
                    Algorithm Lab.
                </p>

            </div>

        `)
        .join("");

}


/* ========================================
   INITIALIZE
   ======================================== */

function initializeGUI() {

    updateDashboard();

    renderOrders();

    renderRestaurants();

    renderRiders();

    updateDispatchOrders();

    renderAlgorithms();

    drawRoadNetwork();

}


initializeGUI();