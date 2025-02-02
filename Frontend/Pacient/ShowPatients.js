const photoUploadInput = document.getElementById('photo-upload');
const patientPhoto = document.getElementById('patient-photo');
const uploadButton = document.getElementById('upload-button');




// Открываем выбор файла при нажатии на кнопку
uploadButton.addEventListener('click', () => {
    photoUploadInput.click();
});

// Обработчик загрузки файла
photoUploadInput.addEventListener('change', (event) => {
    const file = event.target.files[0];

    if (file) {
        // Проверяем, является ли файл изображением
        if (!file.type.startsWith('image/')) {
            alert('Пожалуйста, выберите изображение.');
            return;
        }

        // Создаём URL для отображения загруженного изображения
        const fileURL = URL.createObjectURL(file);
        patientPhoto.src = fileURL;
    }
});

document.addEventListener('DOMContentLoaded', () => {
    console.log('DOM загружен.');

    // Функция для показа конкретного раздела
    window.showSection = function (sectionId) {
        const sections = document.querySelectorAll('.section');

        // Добавляем класс 'hidden' всем секциям
        sections.forEach(section => {
            section.classList.add('hidden');
        });

        // Убираем класс 'hidden' у выбранной секции
        const selectedSection = document.getElementById(sectionId);
        if (selectedSection) {
            selectedSection.classList.remove('hidden');
        } else {
            console.error(`Секция с id "${sectionId}" не найдена.`);
        }
    };

    // Функция для перехода к конфигуратору
    window.navigateToConfigurator = function () {
        window.location.href = 'Configurator/index.html';
    };

    // Функция для перехода к конфигуратору
    window.navigateToCourse = function () {
        window.location.href = 'Course.html';
    };
});
 // Назад
 function goBack() {
    window.history.back();
}


document.addEventListener("DOMContentLoaded", function () {
    // Получаем ID пациента из параметра URL
    const urlParams = new URLSearchParams(window.location.search);
    const patientId = urlParams.get('id'); // Получаем ID пациента

    if (!patientId) {
        alert("ID пациента не найдено!");
        return;
    }

    // Загружаем список пациентов из localStorage
    const patients = JSON.parse(localStorage.getItem('patients'));

    if (!patients) {
        alert("Данные пациентов не найдены!");
        return;
    }

    // Ищем пациента по ID
    const patient = patients.find(p => p.id === parseInt(patientId));

    if (!patient) {
        alert("Пациент не найден!");
        return;
    }

    // Заполняем данные пациента на странице
    document.querySelector("#FirstName").textContent = patient.FirstName || "Не указано";
    document.querySelector("#LastName").textContent = patient.LastName || "Не указано";
    document.querySelector("#MiddleName").textContent = patient.MiddleName || "Не указано";
    document.querySelector("#DateOfBirth").textContent = formatDate(patient.DateOfBirth) || "Не указано";
    document.querySelector("#Address").textContent = patient.Address || "Не указано";
    document.querySelector("#Phone").textContent = patient.Phone || "Не указано";
    document.querySelector("#Email").textContent = patient.Email || "Не указано";
    document.querySelector("#Occupation").textContent = patient.Occupation || "Не указано";
    document.querySelector("#ConsentToDataProcessing").textContent = patient.ConsentToDataProcessing ? "Согласен" : "Не согласен";
    document.querySelector("#ConsentToSMS").textContent = patient.ConsentToSMS ? "Согласен" : "Не согласен";
    document.querySelector("#FillDate").textContent = formatDate(patient.FillDate) || "Не указано";
});

// Функция для форматирования даты
function formatDate(dateString) {
    if (!dateString) return "Нет данных";
    const date = new Date(dateString);
    return date.toLocaleDateString("ru-RU", {
        year: "numeric",
        month: "long",
        day: "numeric"
    });
}
