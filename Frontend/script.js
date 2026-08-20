// =========================================
// TRAFFIC CONGESTION PREDICTION SYSTEM
// FRONTEND JAVASCRIPT
// =========================================


// =========================================
// GET ELEMENTS
// =========================================

const predictionForm =
    document.getElementById("predictionForm");

const resetButton =
    document.getElementById("resetButton");

const predictButton =
    document.getElementById("predictButton");

const resultContent =
    document.getElementById("resultContent");

const totalVehiclesElement =
    document.getElementById("totalVehicles");


// Vehicle inputs

const carsInput =
    document.getElementById("cars");

const bikesInput =
    document.getElementById("bikes");

const busesInput =
    document.getElementById("buses");

const trucksInput =
    document.getElementById("trucks");


// Other inputs

const hourInput =
    document.getElementById("hour");

const minuteInput =
    document.getElementById("minute");

const dateInput =
    document.getElementById("date");

const dayInput =
    document.getElementById("day");


// =========================================
// CURRENT DATE
// =========================================

function displayCurrentDate() {

    const currentDate =
        new Date();

    const day =
        String(
            currentDate.getDate()
        ).padStart(2, "0");

    const month =
        String(
            currentDate.getMonth() + 1
        ).padStart(2, "0");

    const year =
        currentDate.getFullYear();


    document.getElementById(
        "currentDate"
    ).textContent =
        `${day}/${month}/${year}`;
}


displayCurrentDate();


// =========================================
// CALCULATE TOTAL VEHICLES
// =========================================

function calculateTotalVehicles() {

    const cars =
        Number(carsInput.value) || 0;

    const bikes =
        Number(bikesInput.value) || 0;

    const buses =
        Number(busesInput.value) || 0;

    const trucks =
        Number(trucksInput.value) || 0;


    const total =
        cars +
        bikes +
        buses +
        trucks;


    totalVehiclesElement.textContent =
        total.toLocaleString();


    return total;
}


// Update total whenever vehicle count changes

carsInput.addEventListener(
    "input",
    calculateTotalVehicles
);

bikesInput.addEventListener(
    "input",
    calculateTotalVehicles
);

busesInput.addEventListener(
    "input",
    calculateTotalVehicles
);

trucksInput.addEventListener(
    "input",
    calculateTotalVehicles
);


// Initial calculation

calculateTotalVehicles();


// =========================================
// DAY NAME
// =========================================

function getDayName(dayNumber) {

    const days = [
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday",
        "Saturday",
        "Sunday"
    ];


    return days[dayNumber];
}


// =========================================
// DEMO PREDICTION
// =========================================
//
// IMPORTANT:
// This is temporary frontend-only logic.
// Later this will be replaced with:
//
// JavaScript → API → C++ Random Forest
//
// =========================================

function demoPrediction(
    totalVehicles,
    hour
) {

    /*
        This is only for testing the UI.

        It is NOT the trained machine
        learning model.
    */


    // Evening rush hour

    if (
        totalVehicles >= 280 ||
        (
            hour >= 17 &&
            hour <= 20 &&
            totalVehicles >= 220
        )
    ) {

        return "heavy";

    }


    if (
        totalVehicles >= 180 ||
        (
            hour >= 7 &&
            hour <= 9 &&
            totalVehicles >= 150
        )
    ) {

        return "high";

    }


    if (
        totalVehicles >= 90
    ) {

        return "normal";

    }


    return "low";
}


// =========================================
// PREDICTION MESSAGE
// =========================================

function getPredictionMessage(
    prediction
) {

    switch (prediction) {

        case "low":

            return "Traffic flow is light. Roads are expected to remain relatively clear.";

        case "normal":

            return "Traffic conditions are normal with a moderate flow of vehicles.";

        case "high":

            return "Traffic is becoming busy. Some delays may occur.";

        case "heavy":

            return "Severe traffic congestion is expected. Consider an alternative route.";

        default:

            return "Traffic condition could not be determined.";
    }
}


// =========================================
// RESULT ICON
// =========================================

function getPredictionIcon(
    prediction
) {

    switch (prediction) {

        case "low":
            return "🟢";

        case "normal":
            return "🔵";

        case "high":
            return "🟠";

        case "heavy":
            return "🔴";

        default:
            return "🚦";
    }
}


// =========================================
// DISPLAY RESULT
// =========================================

function displayResult(
    prediction,
    totalVehicles
) {

    const hour =
        Number(hourInput.value);

    const minute =
        Number(minuteInput.value);

    const day =
        Number(dayInput.value);


    const time =
        `${String(hour).padStart(2, "0")}:${String(minute).padStart(2, "0")}`;


    const dayName =
        getDayName(day);


    const icon =
        getPredictionIcon(
            prediction
        );


    const message =
        getPredictionMessage(
            prediction
        );


    resultContent.innerHTML = `

        <div class="prediction-result result-${prediction}">

            <div class="result-icon">
                ${icon}
            </div>


            <div class="result-level">
                ${prediction}
            </div>


            <p class="result-message">
                ${message}
            </p>


            <div class="result-total">

                <span>
                    Total Vehicles
                </span>

                <strong>
                    ${totalVehicles.toLocaleString()}
                </strong>

            </div>


            <div class="result-meta">

                <div class="meta-item">

                    <span>
                        TIME
                    </span>

                    <strong>
                        ${time}
                    </strong>

                </div>


                <div class="meta-item">

                    <span>
                        DAY
                    </span>

                    <strong>
                        ${dayName}
                    </strong>

                </div>


                <div class="meta-item">

                    <span>
                        DATE
                    </span>

                    <strong>
                        ${dateInput.value}
                    </strong>

                </div>


                <div class="meta-item">

                    <span>
                        MODEL
                    </span>

                    <strong>
                        Random Forest
                    </strong>

                </div>

            </div>

        </div>

    `;
}


// =========================================
// FORM SUBMIT
// =========================================

predictionForm.addEventListener(
    "submit",
    function (event) {

        event.preventDefault();


        // Get total vehicles

        const totalVehicles =
            calculateTotalVehicles();


        const hour =
            Number(
                hourInput.value
            );


        // Button loading state

        predictButton.classList.add(
            "loading"
        );


        predictButton.innerHTML =
            "⏳ Analyzing Traffic...";


        // Simulate model processing

        setTimeout(
            function () {

                /*
                    TEMPORARY:

                    This calls the frontend demo
                    prediction.

                    We will later replace this
                    with the actual C++ Random
                    Forest API call.
                */

                const prediction =
                    demoPrediction(
                        totalVehicles,
                        hour
                    );


                displayResult(
                    prediction,
                    totalVehicles
                );


                // Restore button

                predictButton.classList.remove(
                    "loading"
                );


                predictButton.innerHTML =
                    "<span>🔮</span> Predict Traffic";


            },
            700
        );

    }
);


// =========================================
// RESET FORM
// =========================================

resetButton.addEventListener(
    "click",
    function () {

        predictionForm.reset();


        // Restore default values

        hourInput.value = 18;

        minuteInput.value = 30;

        dateInput.value = 15;

        dayInput.value = 4;

        carsInput.value = 180;

        bikesInput.value = 80;

        busesInput.value = 40;

        trucksInput.value = 25;


        calculateTotalVehicles();


        resultContent.innerHTML = `

            <div class="result-placeholder">

                <div class="placeholder-icon">
                    🚦
                </div>

                <h3>
                    Ready to Predict
                </h3>

                <p>
                    Enter traffic conditions on the left
                    and click <strong>Predict Traffic</strong>
                    to get a congestion prediction.
                </p>

            </div>

        `;

    }
);


// =========================================
// NAVIGATION ACTIVE STATE
// =========================================

const navItems =
    document.querySelectorAll(
        ".nav-item"
    );


navItems.forEach(
    function (item) {

        item.addEventListener(
            "click",
            function () {

                navItems.forEach(
                    function (nav) {

                        nav.classList.remove(
                            "active"
                        );

                    }
                );


                item.classList.add(
                    "active"
                );

            }
        );

    }
);


// =========================================
// INITIALIZATION
// =========================================

console.log(
    "TrafficAI frontend loaded successfully."
);

console.log(
    "Frontend demo prediction is active."
);

console.log(
    "C++ Random Forest API connection will be added next."
);