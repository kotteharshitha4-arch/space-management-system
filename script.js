let missions = [];
let editingId = null;

const form = document.getElementById("missionForm");

async function loadMissions() {
    try {
        const response = await fetch("/api/missions");
        if (!response.ok) throw new Error("Server error");

        missions = await response.json();
        displayMissions();
    } catch (error) {
        alert("Unable to connect to server!");
    }
}

function displayMissions() {
    const table = document.getElementById("missionTable");
    table.innerHTML = "";

    missions.forEach((mission, index) => {
        const row = document.createElement("tr");

        [
            mission.id,
            mission.name,
            mission.agency,
            mission.destination,
            mission.year,
            mission.status
        ].forEach(value => {
            const cell = document.createElement("td");
            cell.textContent = value;
            row.appendChild(cell);
        });

        const actionCell = document.createElement("td");

        const editButton = document.createElement("button");
        editButton.textContent = "Edit";
        editButton.className = "action-btn";
        editButton.onclick = () => editMission(index);

        const deleteButton = document.createElement("button");
        deleteButton.textContent = "Delete";
        deleteButton.className = "action-btn";
        deleteButton.onclick = () => deleteMission(index);

        actionCell.appendChild(editButton);
        actionCell.appendChild(deleteButton);
        row.appendChild(actionCell);

        table.appendChild(row);
    });

    document.getElementById("totalMissions").textContent = missions.length;

    document.getElementById("completedMissions").textContent =
        missions.filter(m => m.status === "Completed").length;

    document.getElementById("ongoingMissions").textContent =
        missions.filter(m => m.status === "Ongoing").length;

    document.getElementById("destinations").textContent =
        new Set(missions.map(m => m.destination.toLowerCase())).size;
}

async function sendMission(url, mission) {
    const response = await fetch(url, {
        method: "POST",
        headers: {
            "Content-Type": "application/x-www-form-urlencoded"
        },
        body: new URLSearchParams(mission)
    });

    const result = await response.text();

    if (!response.ok ||
        result === "Duplicate ID" ||
        result === "Mission not found" ||
        result === "Unable to save mission") {
        alert(result);
        return false;
    }

    return true;
}

form.addEventListener("submit", async function(event) {
    event.preventDefault();

    const mission = {
        id: document.getElementById("missionId").value.trim(),
        name: document.getElementById("missionName").value.trim(),
        agency: document.getElementById("agency").value.trim(),
        destination: document.getElementById("destination").value.trim(),
        year: document.getElementById("year").value,
        status: document.getElementById("missionStatus").value
    };

    if (editingId === null &&
        missions.some(m => String(m.id) === mission.id)) {
        alert("Mission ID already exists!");
        return;
    }

    if (editingId !== null) {
        mission.id = editingId;
    }

    try {
        const url = editingId === null ? "/api/add" : "/api/update";

        if (await sendMission(url, mission)) {
            editingId = null;
            form.reset();
            await loadMissions();
            alert("Mission saved successfully!");
        }
    } catch (error) {
        alert("Unable to save mission!");
    }
});

async function deleteMission(index) {
    if (!confirm("Are you sure you want to delete this mission?")) {
        return;
    }

    try {
        if (await sendMission("/api/delete", {
            id: missions[index].id
        })) {
            await loadMissions();
            alert("Mission deleted!");
        }
    } catch (error) {
        alert("Unable to delete mission!");
    }
}

function editMission(index) {
    const mission = missions[index];

    editingId = mission.id;

    document.getElementById("missionId").value = mission.id;
    document.getElementById("missionName").value = mission.name;
    document.getElementById("agency").value = mission.agency;
    document.getElementById("destination").value = mission.destination;
    document.getElementById("year").value = mission.year;
    document.getElementById("missionStatus").value = mission.status;

    document.getElementById("add").scrollIntoView();
}

document.getElementById("searchInput").addEventListener("input", function() {
    const search = this.value.toLowerCase();

    document.querySelectorAll("#missionTable tr").forEach(row => {
        row.style.display =
            row.textContent.toLowerCase().includes(search) ? "" : "none";
    });
});

loadMissions();