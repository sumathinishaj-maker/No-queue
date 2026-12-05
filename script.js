let patients = [];
let servedCount = 0;

function addPatient() {
    let name = document.getElementById("patientName").value;
    let age = document.getElementById("patientAge").value;
    let priority = document.getElementById("priority").value;

    if (name.trim() === "" || age === "" || Number(age) <= 0) {
        alert("Please enter a valid patient name and age.");
        return;
    }

    let patient = {
        id: Date.now(),
        name: name,
        age: age,
        priority: priority
    };

    patients.push(patient);

    // High-priority patients appear first in this demo
    patients.sort((a, b) =>
        (b.priority === "High") - (a.priority === "High")
    );

    document.getElementById("patientName").value = "";
    document.getElementById("patientAge").value = "";

    displayQueue();
}

function displayQueue() {
    let queueList = document.getElementById("queueList");

    queueList.innerHTML = "";

    if (patients.length === 0) {
        queueList.innerHTML = "No patients in the queue.";
    }

    patients.forEach((patient, index) => {
        queueList.innerHTML += `
            <div class="patient">
                <strong>${index + 1}. ${patient.name}</strong><br>
                Age: ${patient.age}<br>
                Priority: ${patient.priority}
            </div>
        `;
    });

    document.getElementById("totalPatients").innerText =
        patients.length + servedCount;

    document.getElementById("waitingPatients").innerText =
        patients.length;

    document.getElementById("servedPatients").innerText =
        servedCount;
}

function servePatient() {
    if (patients.length === 0) {
        alert("No patients waiting!");
        return;
    }

    let served = patients.shift();

    servedCount++;

    alert("Patient served: " + served.name);

    displayQueue();
}

displayQueue();
