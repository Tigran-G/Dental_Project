const API_URL = "http://localhost:9091"; // Backend address

// Getting data from localStorage
const clinic_id = Number(localStorage.getItem("clinic_id"));
const doctor_id = Number(localStorage.getItem("doctor_id"));
const role = localStorage.getItem("role");
const user_id = Number(localStorage.getItem("userId"));

document.addEventListener("DOMContentLoaded", async function () {
    const patientsList = document.getElementById("patients-list");

    // Handle patient form submission for creating a new patient
    if (document.getElementById("Pacient-create")) {
        document.getElementById("Pacient-create").addEventListener("submit", async function (e) {
            e.preventDefault();

            const FirstName = document.getElementById("FirstName").value;
            const LastName = document.getElementById("LastName").value;
            const MiddleName = document.getElementById("MiddleName").value;
            const Gender = document.getElementById("Gender").value;
            const DateOfBirth = document.getElementById("DateOfBirth").value;
            const Address = document.getElementById("Address").value;
            const Phone = document.getElementById("Phone").value;
            const Email = document.getElementById("Email").value;
            const Occupation = document.getElementById("Occupation").value;
            const ConsentToDataProcessing = document.getElementById("ConsentToDataProcessing").checked;
            const ConsentToSMS = document.getElementById("ConsentToSMS").checked;
            const CreatedAt = document.getElementById("CreatedAt").value;
            const userData = { FirstName, LastName, MiddleName, Gender, DateOfBirth, Address, Phone, 
                               Email, Occupation, ConsentToDataProcessing, ConsentToSMS, CreatedAt, clinic_id };

            try {
                const response = await fetch('http://localhost:9091/add_patients', {
                    method: 'POST',
                    headers: {
                        'Content-Type': 'application/json',
                    },
                    body: JSON.stringify(userData),
                });

                const messageElement = document.getElementById("message");

                if (response.ok) {
                    const result = await response.json();
                    messageElement.textContent = result.message || "Пациент успешно добавлен!";
                    messageElement.style.color = "#28a745";
                    window.location.href = "patients.html";
                } else {
                    const errorData = await response.json();
                    messageElement.textContent = errorData.message || "Ошибка при добавлении пациента.";
                    messageElement.style.color = "#d9534f";
                }
            } catch (error) {
                console.error('Ошибка:', error);
                document.getElementById("message").textContent = "Произошла ошибка, попробуйте позже.";
                document.getElementById("message").style.color = "#d9534f";
            }
        });
    }

    // Display patient list
    const endpoint = role === "admin" 
        ? "/get_today_patients" 
        : "/get_today_patients_by_doctor_id";

    const requestBody = role === "admin"
        ? { clinic_id }  // Admin can get all patients
        : { clinic_id, doctor_id }; // Doctors get their own patients

    try {
        const response = await fetch(`${API_URL}${endpoint}`, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify(requestBody)
        });

        if (!response.ok) throw new Error(`Ошибка загрузки данных: ${response.status}`);

        const responseJson = await response.json();
        console.log("Ответ сервера:", responseJson);

        let patients = Array.isArray(responseJson) 
            ? responseJson 
            : responseJson.patients || [];

        localStorage.setItem('patients', JSON.stringify(patients));

        patientsList.innerHTML = ""; // Clear list

        if (patients.length === 0) {
            patientsList.innerHTML = "<p>Сегодня нет записанных пациентов.</p>";
            return;
        }

        patients.forEach(patient => {
            const patientDiv = document.createElement("div");
            patientDiv.classList.add("patient");

            const name = document.createElement("p");
            name.classList.add("name");
            name.textContent = `${patient.FirstName} ${patient.LastName}`;

            const age = calculateAge(patient.DateOfBirth);

            const lastVisit = patient.last_visit 
                ? formatDate(patient.last_visit) 
                : "Нет данных";

            const details = document.createElement("p");
            details.classList.add("details");
            details.textContent = `Возраст: ${age} | Последний визит: ${lastVisit}`;

            const link = document.createElement("a");
            link.href = patient.id 
                ? `showpatients.html?id=${patient.id}` 
                : "showpatients.html";
            link.classList.add("add-patient-btn");
            link.textContent = "Просмотр";

            patientDiv.append(name, details, link);
            patientsList.appendChild(patientDiv);
        });
    } catch (error) {
        console.error("Ошибка:", error);
        patientsList.innerHTML = "<p>Не удалось загрузить данные.</p>";
    }
});

// Function for calculating age from birthdate
function calculateAge(dateOfBirth) {
    if (!dateOfBirth) return "Неизвестно";
    
    const birthDate = new Date(dateOfBirth);
    if (isNaN(birthDate)) return "Неизвестно";

    const today = new Date();
    let age = today.getFullYear() - birthDate.getFullYear();
    
    const monthDiff = today.getMonth() - birthDate.getMonth();
    if (monthDiff < 0 || (monthDiff === 0 && today.getDate() < birthDate.getDate())) {
        age--;
    }
    
    return age;
}

function displaySearchResults(data) {
    const patientsList = document.getElementById("patients-list");
    patientsList.innerHTML = '';  // Clear the list

    if (data.message || data.error) {
        alert(data.message || data.error);  // Show a message if no patients are found
        return;
    }

    if (data.length === 0) {
        patientsList.innerHTML = "<p>Пациент не найден.</p>";
        return;
    }

    data.forEach(patient => {
        const patientDiv = document.createElement("div");
        patientDiv.classList.add("patient");
        patientDiv.dataset.id = patient.id; // Remember the patient ID

        const name = document.createElement("p");
        name.classList.add("name");
        name.textContent = `${patient.FirstName} ${patient.LastName}`;

        const details = document.createElement("p");
        details.classList.add("details");
        details.textContent = `Телефон: ${patient.Phone}`;

        // Create the "Просмотр" button
        const link = document.createElement("a");
        link.href = patient.id 
            ? `showpatients.html?id=${patient.id}` 
            : "showpatients.html";
        link.classList.add("add-patient-btn");
        link.textContent = "Просмотр";

        // Append the "Просмотр" button to the patientDiv
        patientDiv.append(name, details, link);
        patientsList.appendChild(patientDiv);
    });
}

// Function for searching patients
function searchPatient() {
    const firstName = document.getElementById("firstName").value;
    const lastName = document.getElementById("lastName").value;
    const middleName = document.getElementById("middleName").value;
    const phone = document.getElementById("phone").value;

    fetch('http://localhost:9091/Search_Patient', {
        method: 'POST',
        headers: {
            'Content-Type': 'application/json'
        },
        body: JSON.stringify({
            FirstName: firstName,
            LastName: lastName,
            MiddleName: middleName,
            Phone: phone,
            clinic_id: Number(clinic_id)
        })
    })
    .then(response => response.json())
    .then(data => {
        displaySearchResults(data);
    })
    .catch(error => {
        console.error('Error:', error);
    });
}

// Function to format last visit date
function formatDate(dateString) {
    if (!dateString) return "Нет данных";

    const date = new Date(dateString);
    if (isNaN(date)) return "Нет данных";

    return date.toLocaleDateString("ru-RU", {
        year: "numeric",
        month: "long",
        day: "numeric"
    });
}