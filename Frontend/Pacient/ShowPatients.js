
function getPatientIdFromURL() {
    const urlParams = new URLSearchParams(window.location.search);
    return urlParams.get('id');
}

// Function to fetch patient data by ID
async function getPatientById(patientId) {
    try {
        const response = await fetch(`http://localhost:9091/patient/${patientId}`);

        if (!response.ok) {
            throw new Error('Patient not found');
        }

        const patient = await response.json();

        // Now you can update the page with patient details
        document.getElementById("patient-name").textContent = `${patient.FirstName} ${patient.LastName}`;
        document.getElementById("patient-phone").textContent = `Телефон: ${patient.Phone}`;
        document.getElementById("patient-email").textContent = `Email: ${patient.Email}`;
        document.getElementById("patient-occupation").textContent = `Профессия: ${patient.Occupation}`;
        document.getElementById("patient-address").textContent = `Адрес: ${patient.Address}`;
        document.getElementById("patient-dateofbirth").textContent = `Дата рождения: ${patient.DateOfBirth}`;
        // Add more patient details here as needed

    } catch (error) {
        console.error('Error fetching patient:', error);
        document.getElementById("patient-details").textContent = "Произошла ошибка при загрузке данных пациента.";
    }
}

// Call this function when the page loads
document.addEventListener("DOMContentLoaded", function () {
    const patientId = getPatientIdFromURL();
    if (patientId) {
        getPatientById(patientId);
    }
});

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
        // Получаем параметр ID пациента из URL
        const urlParams = new URLSearchParams(window.location.search);
        const patientId = urlParams.get('id'); 
    
        // Создаём ссылку на курс с параметром patientId
        const link = document.createElement("a");
        link.href = `Course.html?id=${patientId}`;  // Указываем ссылку на страницу с курсом
    
        // Добавляем ссылку в DOM, если нужно (если не нужно, можно просто использовать window.location.href)
        document.body.appendChild(link);
    
        // Перенаправляем на страницу курса
        link.click();  // Имитируем клик по ссылке, чтобы браузер открыл новый адрес
    
        // Удаляем ссылку из DOM, если она не нужна
        document.body.removeChild(link);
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
