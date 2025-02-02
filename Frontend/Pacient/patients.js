
document.addEventListener("DOMContentLoaded", async function () {
    const patientsList = document.getElementById("patients-list");
    let doctor_id = 1; // ID доктора

    try {
        const response = await fetch("http://localhost:9091/get_today_patients", {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ doctor_id })
        });

        if (!response.ok) throw new Error(`Ошибка загрузки данных: ${response.status}`);

        const responseJson = await response.json();
        console.log("Ответ сервера:", responseJson);

        let patients = [];
        if (Array.isArray(responseJson)) {
            patients = responseJson;
        } else if (responseJson.patients && Array.isArray(responseJson.patients)) {
            patients = responseJson.patients;
        } else {
            console.warn("Неожиданный формат ответа:", responseJson);
        }

        localStorage.setItem('patients', JSON.stringify(patients));

        patientsList.innerHTML = ""; // Очищаем список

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

            // Расчет возраста
            const age = calculateAge(patient.DateOfBirth);

            // Форматирование даты последнего визита
            const lastVisit = formatDate(patient.FillDate);

            const details = document.createElement("p");
            details.classList.add("details");
            details.textContent = `Возраст: ${age} | Последний визит: ${lastVisit}`;

            const link = document.createElement("a");
            link.href = patient.id ? `showpatients.html?id=${patient.id}` : "showpatients.html";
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

// Функция для расчета возраста по дате рождения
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

// Функция для форматирования даты последнего визита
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

