const savedClinicInfo = localStorage.getItem("clinicInfo");
const clinic_id = Number(localStorage.getItem("clinic_id"));
const doctor_id = localStorage.getItem("doctor_id");
const role = localStorage.getItem("role");
const url = 'http://localhost:9091';
const calendarContainer = document.getElementById('calendar-container');
const overlay = document.getElementById('overlay');
const timeContainer = document.getElementById('time-container');
const monthYear = document.getElementById('month-year');
const calendarDates = document.getElementById('calendar-dates');
let currentDate = new Date();
let doctors = [];

const selectedDateElement = document.getElementById('selected-date');

let selectedDate = new Date(); // Initialize with today’s date
let currentView = "month";     // Default to month view
let startDate = null;
let endDate = null;
const weekDays = ["Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"];
const calendarContent = document.getElementById("calendar-sidebar");
const calendarTitle = document.getElementById("right_calendar-title");
const prevButton = document.getElementById("prev-period");
const nextButton = document.getElementById("next-period");



const showCalendarButton = document.getElementById('show-calendar');

const timeSlots = document.getElementById('time-slots');
const durationSelect = document.getElementById('duration');

// Function to request appointments within a date range
async function fetchSelectedAppointments(startDate, endDate) {
    return await postData(
        role === "doctor" ? "get_selected_appotiments_by_doctor_id" : "get_selected_appotiments",
        { clinic_id: clinic_id, doctor_id: doctor_id || undefined, startDate, endDate }
    );
}

// Function to select a date and send request
function selectDate(dayDiv, dayDate) {
    const dateStr = dayDate.toISOString().split('T')[0];

    if (!startDate) {
        startDate = dateStr;
        endDate = null;
        document.querySelectorAll(".day.selected").forEach(d => d.classList.remove("selected"));
        dayDiv.classList.add("selected");
    } else if (!endDate) {
        if (new Date(dateStr) >= new Date(startDate)) {
            endDate = dateStr;
            highlightSelectedRange();
            fetchSelectedAppointments(startDate, endDate);
        } else {
            startDate = dateStr;
            endDate = null;
            document.querySelectorAll(".day.selected").forEach(d => d.classList.remove("selected"));
            dayDiv.classList.add("selected");
        }
    } else {
        startDate = dateStr;
        endDate = null;
        document.querySelectorAll(".day.selected").forEach(d => d.classList.remove("selected"));
        dayDiv.classList.add("selected");
    }
}

// Highlight the selected date range
function highlightSelectedRange() {
    document.querySelectorAll(".day").forEach(dayDiv => {
        const dayDate = new Date(dayDiv.dataset.date);
        if (startDate && endDate && dayDate >= new Date(startDate) && dayDate <= new Date(endDate)) {
            dayDiv.classList.add("selected");
            dayDiv.style.backgroundColor = 'red';  // Color selected date range in red
        } else {
            dayDiv.style.backgroundColor = '';  // Remove previous background color
        }
    });
}

// Render the calendar (week/month view)
function renderCalendar(view = "month") {
    calendarContent.innerHTML = ""; // Clear previous content

    if (view === "week") {
        const startOfWeek = new Date(currentDate);
        startOfWeek.setDate(currentDate.getDate() - currentDate.getDay()); // Start of the week (Sunday)

        calendarTitle.textContent = `Week of ${startOfWeek.toLocaleDateString()}`;

        weekDays.forEach((day) => {
            const dayDiv = document.createElement("div");
            dayDiv.className = "day";
            dayDiv.textContent = day;
            calendarContent.appendChild(dayDiv);
        });

        for (let i = 0; i < 7; i++) {
            const dayDate = new Date(startOfWeek);
            dayDate.setDate(startOfWeek.getDate() + i);

            const dayDiv = document.createElement("div");
            dayDiv.className = "day";
            dayDiv.textContent = dayDate.getDate();
            dayDiv.dataset.date = dayDate.toISOString().split('T')[0];

            if (dayDate.toDateString() === new Date().toDateString()) {
                dayDiv.classList.add("today");
                //dayDiv.style.backgroundColor = 'green';  // Today's date in light blue
            }

            dayDiv.addEventListener("click", () => selectDate(dayDiv, dayDate));
            calendarContent.appendChild(dayDiv);
        }
    } else if (view === "month") {
        calendarTitle.textContent = currentDate.toLocaleString("default", { month: "long", year: "numeric" });

        weekDays.forEach((day) => {
            const dayDiv = document.createElement("div");
            dayDiv.className = "day";
            dayDiv.textContent = day;
            calendarContent.appendChild(dayDiv);
        });

        const year = currentDate.getFullYear();
        const month = currentDate.getMonth();
        const firstDay = new Date(year, month, 1).getDay();
        const daysInMonth = new Date(year, month + 1, 0).getDate();

        for (let i = 0; i < firstDay; i++) {
            const emptyDiv = document.createElement("div");
            emptyDiv.className = "day empty";
            calendarContent.appendChild(emptyDiv);
        }

        for (let day = 1; day <= daysInMonth; day++) {
            const dayDate = new Date(year, month, day);
            const dayDiv = document.createElement("div");
            dayDiv.className = "day";
            dayDiv.textContent = day;
            dayDiv.dataset.date = dayDate.toISOString().split('T')[0];

            if (day === new Date().getDate() && month === new Date().getMonth() && year === new Date().getFullYear()) {
                dayDiv.classList.add("today");
                dayDiv.style.backgroundColor = 'lightblue';  // Today's date in light blue
            }

            dayDiv.addEventListener("click", () => selectDate(dayDiv, dayDate));
            calendarContent.appendChild(dayDiv);
        }
    }

    highlightSelectedRange();
}

// Handle previous and next buttons for navigation
prevButton.addEventListener("click", () => {
    if (currentView === "week") {
        currentDate.setDate(currentDate.getDate() - 7);
    } else if (currentView === "month") {
        currentDate.setMonth(currentDate.getMonth() - 1);
    }
    renderCalendar(currentView);
});

nextButton.addEventListener("click", () => {
    if (currentView === "week") {
        currentDate.setDate(currentDate.getDate() + 7);
    } else if (currentView === "month") {
        currentDate.setMonth(currentDate.getMonth() + 1);
    }
    renderCalendar(currentView);
});

// Initial render
renderCalendar(currentView);


function openCalendarFromModal() {
  console.log("Кнопка 'Время' в модальном окне нажата");

  const modal = document.getElementById('appointment-modal');
  const calendarContainer = document.getElementById('calendar-container');
  const overlay = document.getElementById('overlay');
  const sectionTime = document.getElementById('Time');

  if (!modal || !calendarContainer || !overlay || !sectionTime) {
    console.error("Ошибка: Не найдены элементы модального окна или календаря!");
    return;
  }

  // Закрываем модальное окно
  modal.classList.add('hidden');

  // Показываем секцию с календарём и затемняем фон
  sectionTime.classList.remove('hidden'); // ✅ Показываем всю секцию
  calendarContainer.classList.remove('hidden'); // ✅ Показываем сам календарь
  overlay.classList.remove('hidden'); // ✅ Затемняем фон

  // Рендерим календарь
  showCalendar();

  console.log("Календарь открыт!");
}


// Инициализация календаря
function showCalendar() {
  renderChoose_Calendar(new Date());
  calendarContainer.classList.remove('hidden');
  timeContainer.classList.add('hidden');
  overlay.classList.remove('hidden');
}


// Функция для рендера выбора даты в календаре
function renderChoose_Calendar(date) {
  const year = date.getFullYear();
  const month = date.getMonth();
  const firstDayOfMonth = (new Date(year, month, 1).getDay() + 6) % 7; // Смещение, чтобы неделя начиналась с понедельника
  const lastDateOfMonth = new Date(year, month + 1, 0).getDate();
  const calendarDates = document.getElementById('calendar-dates');
  const monthYear = document.getElementById('month-year');

  if (!calendarDates || !monthYear) {
    console.error("Ошибка: Элементы календаря не найдены!");
    return;
  }

  monthYear.textContent = date.toLocaleString('ru-RU', { month: 'long', year: 'numeric' });
  calendarDates.innerHTML = '';

  // Заполняем пустые ячейки перед началом месяца
  for (let i = 0; i < firstDayOfMonth; i++) {
    const emptyDate = document.createElement('div');
    emptyDate.classList.add('empty-date');
    calendarDates.appendChild(emptyDate);
  }

  // Заполняем даты месяца
  for (let i = 1; i <= lastDateOfMonth; i++) {
    const dateElement = document.createElement('div');
    dateElement.textContent = i;
    dateElement.classList.add('date');

    const currentDate = new Date(year, month, i);
    dateElement.dataset.date = currentDate.toISOString().split('T')[0];

    // Подсветка сегодняшнего дня
    if (
      i === new Date().getDate() &&
      month === new Date().getMonth() &&
      year === new Date().getFullYear()
    ) {
      dateElement.classList.add('today');
    }

    // Добавление кликабельности на дату
    dateElement.addEventListener('click', () => {
      selectedDate = currentDate;
      showTimeSelection(selectedDate);
    });

    calendarDates.appendChild(dateElement);
  }
}



// Переход между месяцами
document.getElementById('prev-month').addEventListener('click', () => {
  currentDate.setMonth(currentDate.getMonth() - 1);
  renderCalendar(currentDate);
});

document.getElementById('next-month').addEventListener('click', () => {
  currentDate.setMonth(currentDate.getMonth() + 1);
  renderCalendar(currentDate);
});



// Показываем выбор времени после выбора даты
function showTimeSelection(date) {
  if (!date) return;
  calendarContainer.classList.add('hidden');
  timeContainer.classList.remove('hidden');
  selectedDateElement.textContent = `Выбранная дата: ${date.toLocaleDateString('ru-RU')}`;
  renderTimeSlots();
}

// Закрытие календаря/выбора времени при клике на overlay
overlay.addEventListener('click', () => {
  calendarContainer.classList.add('hidden');
  timeContainer.classList.add('hidden');
  overlay.classList.add('hidden');
});

// Генерация временных слотов
function renderTimeSlots() {
  if (!selectedDate) return;
  const duration = parseInt(durationSelect.value, 10) || 30;
  timeSlots.innerHTML = '';

  for (let hours = 8; hours < 20; hours++) {
    for (let minutes = 0; minutes + duration <= 60; minutes += duration) {
      const timeString = `${hours.toString().padStart(2, '0')}:${minutes.toString().padStart(2, '0')}`;
      const timeButton = document.createElement('button');
      timeButton.textContent = timeString;
      timeButton.classList.add('time-button');
      timeButton.addEventListener('click', () => setAppointmentTime(selectedDate, timeString));
      timeSlots.appendChild(timeButton);
    }
  }
}



// ==================== ВЫБОР ВРЕМЕНИ ====================
function setAppointmentTime(date, time) {
  if (!date || !time) {
    console.error("Ошибка: Дата или время не выбраны!");
    return;
  }

  const selectedTime = `${date.toLocaleDateString('ru-RU')} ${time}`;
  const appointmentTimeElement = document.getElementById('selected-appointment-time');

  if (!appointmentTimeElement) {
    console.error("Ошибка: Элемент #selected-appointment-time не найден!");
    return;
  }

  // Обновляем выбранное время в модальном окне
  appointmentTimeElement.textContent = `Выбрано: ${selectedTime}`;
  appointmentTimeElement.dataset.datetime = selectedTime;

  console.log("Выбранное время:", selectedTime);

  // Закрываем выбор времени и возвращаем модальное окно
  document.getElementById('time-container').classList.add('hidden');
  document.getElementById('overlay').classList.add('hidden');
  document.getElementById('appointment-modal').classList.remove('hidden');
}


function checkIfAdmin() {
  
  if (role === 'admin') {
      // Показываем выбор доктора
      document.getElementById('doctor-select-container').classList.remove('hidden');
  } else {
      // Скрываем выбор доктора, если не админ
      document.getElementById('doctor-select-container').classList.add('hidden');
  }
}


// Получить список процедур
async function loadProcedures() {
  try {
      const data = await postData("get_procedures_type", { clinic_id });
      
      // Ensure that the response is an array (not in a 'documents' property)
      if (!Array.isArray(data)) {
          console.error("Ошибка загрузки процедур: Ожидаем массив.", data);
          return [];
      }

      // If successful, return the procedures
      return data;
  } catch (error) {
      // Handle errors if the API request fails
      console.error("Ошибка запроса процедур:", error);
      return [];
  }
}


// Function to load patients from the server
async function loadPatients() {
  try {
      const data = await postData("Search_Patient", { clinic_id });

      // Ensure the response is an array
      if (!Array.isArray(data)) {
          console.error("Ошибка загрузки пациентов: Ожидаем массив.", data);
          return [];
      }

      return data; // Return the array of patients
  } catch (error) {
      console.error("Ошибка запроса пациентов:", error);
      return [];
  }
}

// Function to populate the patient list
async function populatePatientList() {
  const patients = await loadPatients(); // Fetch patients from the API

  const patientSelect = document.getElementById('patient-select');
  patientSelect.innerHTML = ""; // Clear previous options

  // Add default "Select a patient" option
  const defaultOption = document.createElement('option');
  defaultOption.textContent = "Пациент";
  patientSelect.appendChild(defaultOption);

  // Add each patient as an option
  patients.forEach(patient => {
      const option = document.createElement('option');
      option.value = patient.id;
      option.textContent = `${patient.FirstName} ${patient.LastName} ${patient.MiddleName} (${patient.Phone})`;
      patientSelect.appendChild(option);
  });
}

// Function to search patients based on input value
async function searchPatient() {
  const searchValue = document.getElementById('search-patient').value.toLowerCase();
  const patientSelect = document.getElementById('patient-select');

  // Fetch patients from the API
  const patients = await loadPatients();

  // Clear current list, add default option
  patientSelect.innerHTML = "<option>Пациент</option>";

  if (searchValue.trim() === "") {
    // If search input is empty, populate the full list
    populatePatientList();
    return;
  }

  // Filter patients based on search value (name or phone)
  const filteredPatients = patients.filter(patient => {
      return patient.FirstName.toLowerCase().includes(searchValue) || patient.Phone.includes(searchValue);
  });

  // Add filtered patients to the select options
  filteredPatients.forEach(patient => {
      const option = document.createElement('option');
      option.value = patient.id;
      option.textContent = `${patient.FirstName} ${patient.LastName} ${patient.MiddleName} (${patient.Phone})`;
      patientSelect.appendChild(option);
  });
}
document.getElementById("patient-select").addEventListener("change", async function () {
  const patientId = this.value;
  if (!patientId) return;

  const activeCoursesContainer = document.getElementById("active-courses-container");
  const activeCoursesDiv = document.getElementById("active-courses");
  activeCoursesContainer.classList.add("hidden"); // По умолчанию скрываем

  try {
      // Запрос на активные процедуры пациента
      const response = await fetch(`${url}/GetActiveCoursePatient`, {
          method: "POST",
          headers: { "Content-Type": "application/json" },
          body: JSON.stringify({ clinic_id: Number(clinic_id), doctor_id, patient_id: patientId })
      });
      const data = await response.json();

      if (!data.course_id || data.procedures.length === 0) {
          console.log("Нет активных процедур, ничего не меняем.");
          return; // ✅ Если нет активных процедур — ничего не делаем
      }

      console.log(`✅ У пациента есть активные процедуры`);

      let addedProcedureIds = new Set();
      activeCoursesDiv.innerHTML = ""; // Очищаем список активных курсов

      data.procedures.forEach(proc => {
          // Добавляем активные процедуры в список выбора
          const option = document.createElement("option");
          option.value = proc.id;
          option.textContent = `⭐ ${proc.name}`;
          document.getElementById("procedure-select").prepend(option);
          addedProcedureIds.add(proc.id);

          // Добавляем в отдельный блок
          const courseItem = document.createElement("div");
          courseItem.classList.add("active-course-item");
          courseItem.textContent = `🔹 ${proc.name} (${proc.category}) - ${proc.price}₽`;
          activeCoursesDiv.appendChild(courseItem);
      });

      activeCoursesContainer.classList.remove("hidden"); // Показываем блок с активными курсами
  } catch (error) {
      console.error("❌ Ошибка загрузки активных процедур пациента:", error);
  }
});


async function openAppointmentModal() {
  checkIfAdmin();
  populatePatientList();
  populateDoctorList();
  const modal = document.getElementById("appointment-modal");
  modal.classList.remove("hidden"); // ✅ Убираем скрытие
  modal.classList.add("visible");   // ✅ Добавляем видимость
  const procedureSelect = document.getElementById("procedure-select");
  procedureSelect.innerHTML = "";
  
  let storedProcedures = await loadProcedures();
  
  if (!Array.isArray(storedProcedures)) storedProcedures = [];
  
  if (storedProcedures.length === 0) {
    alert("Нет доступных процедур.");
    return;
  }
  
  // Populate the procedure select options
  storedProcedures.forEach(proc => {
    const option = document.createElement("option");
    option.value = JSON.stringify({
      procedure_id: proc.id
    });
    option.textContent = `Процедура: ${proc.name} (${proc.category}) | Цена: ${proc.price} | Длительность: ${proc.duration_minutes} мин | Описание: ${proc.description}`;
    procedureSelect.appendChild(option);
  });
  
  // Add event listener for selecting a procedure
  procedureSelect.addEventListener("change", function() {
    const selectedOption = this.options[this.selectedIndex].text;
    const parts = selectedOption.split('|'); // Разбиваем строку по "|"
    
    document.getElementById('procedure_name').textContent = parts[0]?.trim() || 'Не указано';
    document.getElementById('description').textContent = parts[1]?.trim() || 'Не указано';
    document.getElementById('price').placeholder = parts[2]?.trim() || '...';
    document.getElementById('duration_minutes').placeholder = parts[3]?.trim() || '...';
    document.getElementById('procedure_description').placeholder = parts[4]?.trim() || 'Не указано';
  });
  


  modal.classList.remove("hidden");
}

function closeAppointmentModal() {
  const modal = document.getElementById('appointment-modal');
  modal.classList.add('hidden');
  modal.classList.remove('visible');
}


async function saveAppointment(event) {
  event.preventDefault(); // Предотвращает изменение URL

  const urlParams = new URLSearchParams(window.location.search);
  const doctorID = (role !== "admin") ? doctor_id : document.getElementById('doctor-select').value;
  const patientId = Number(document.getElementById("patient-select").value); // Берём ID из select
  const Course_Create_Date = new Date().toISOString().split('T')[0];
  const Course_End_Date = new Date().toISOString().split('T')[0];

  const procedureSelect = document.getElementById('procedure-select');
  if (!procedureSelect.value) {
      alert("Выберите процедуру.");
      return;
  }

  const procedureData = JSON.parse(procedureSelect.value);
  const selectedTime = document.getElementById('selected-appointment-time').dataset.datetime;
  const toothInput = document.getElementById('tooth_number');
  const tooth_id = toothInput.value ? Number(toothInput.value) : null; // Проверяем ввод
  const current_price = Number(document.getElementById('procedure-price').value) || 0;
  const current_duration_minutes = Number(document.getElementById('procedure-duration').value) || 0;
  const notes = document.getElementById('procedure-description').value || "";

  // Проверяем обязательные поля
  if (!doctorID) {
      alert("Ошибка: не определён ID доктора.");
      return;
  }

  if (!patientId) {
      alert("Ошибка: не выбран пациент.");
      return;
  }

  if (!selectedTime) {
      alert("Ошибка: выберите дату и время.");
      return;
  }

  console.log("📌 Информация перед отправкой:", {
      clinic_id,
      doctor_id: doctorID,
      patient_id: patientId,
      procedure_type_id: Number(procedureData.procedure_id),
      datetime: selectedTime,
      tooth_id,
      current_price,
      duration_minutes: current_duration_minutes,
      notes,
      start_date: Course_Create_Date,
      end_date: Course_End_Date
  });

  const requestBody = {
      clinic_id,
      doctor_id: Number(doctorID),
      patient_id: patientId,
      procedure_type_id: Number(procedureData.procedure_id),
      datetime: selectedTime,
      tooth_id,
      current_price,
      duration_minutes: current_duration_minutes,
      notes,
      start_date: Course_Create_Date,
      end_date: Course_End_Date
  };

  try {
      const response = await fetch("http://localhost:9091/Create_course_and_appoitment", {
          method: "POST",
          headers: { "Content-Type": "application/json" },
          body: JSON.stringify(requestBody),
      });

      const data = await response.json();
      if (response.ok && (data.status === "success" || data.message === "Запись добавлена успешно")) {
          alert("Встреча успешно назначена!");
          closeAppointmentModal();
      } else {
          console.error("Ошибка сервера:", data.message);
          alert(`Ошибка: ${data.message}`);
      }

  } catch (error) {
      console.error("Ошибка запроса:", error);
      alert("Произошла ошибка. Попробуйте снова.");
  }
}

// Открыть страницу с деталями записи
function viewAppointmentDetails(appointmentId) {
    window.location.href = `../Pacient/showpatients.html?id=${appointmentId}`;
}

async function displayNextAppointment(appointments) {
  try {
      const notificationMessage = document.getElementById("notification-message");

      if (appointments && appointments.length > 0) {
          // Сортируем встречи по времени, добавляя текущую дату
          appointments.sort((a, b) => {
              const aTime = new Date(`${new Date().toDateString()} ${a.appointment_time}`);
              const bTime = new Date(`${new Date().toDateString()} ${b.appointment_time}`);
              return aTime - bTime;
          });

          // Находим следующую встречу
          const nextAppointment = appointments.find(appointment => new Date(`${new Date().toDateString()} ${appointment.appointment_time}`) > new Date());

          if (nextAppointment) {
              // Обновляем текст сообщения с информацией о следующем приёме
              notificationMessage.textContent = `Next appointment: ${nextAppointment.appointment_time} ${nextAppointment.patient_info.FirstName} ${nextAppointment.patient_info.LastName}`;
          } else {
              // Если нет встреч, показываем сообщение о том, что встреч нет
              notificationMessage.textContent = "No upcoming appointments.";
          }
      } else {
          // Если нет данных о встречах, показываем соответствующее сообщение
          notificationMessage.textContent = "No appointments for today.";
      }
  } catch (error) {
      console.error("Error fetching appointments:", error);
      document.getElementById("notification-message").textContent = "An error occurred. Please try again.";
  }
}


// ==================== ФУНКЦИЯ ДЛЯ ОТПРАВКИ API-ЗАПРОСОВ ====================
async function postData(endpoint, data) {
    try {
        console.log(`Запрос: ${endpoint}`, data);
        const response = await fetch(`${url}/${endpoint}`, {
            method: "POST",
            headers: { "Content-Type": "application/json" },
            body: JSON.stringify(data)
        });

        const result = await response.json();
        console.log(`Ответ от сервера (${endpoint}):`, result);
        return result;
    } catch (error) {
        console.error(`Ошибка запроса (${endpoint}):`, error);
        return null;
    }
}

// ==================== ЗАПРОСЫ НА ПОЛУЧЕНИЕ ВСТРЕЧ ====================

// Получить приёмы на сегодня
async function getTodayAppointments() {
    return await postData(
        role === "doctor" ? "get_today_appointments_by_doctor_id" : "get_today_appointments",
        { clinic_id, doctor_id: role === "doctor" ? doctor_id : undefined }
    );
}

// Получить приёмы на неделю
async function fetchWeekAppointments() {
    return await postData(
        role === "doctor" ? "get_week_appointments_by_doctor_id" : "get_week_appointments",
        { clinic_id, doctor_id: role === "doctor" ? doctor_id : undefined }
    );
}

// Получить приёмы на месяц
async function fetchMonthAppointments() {
    return await postData(
        role === "doctor" ? "get_month_appointments_by_doctor_id" : "get_month_appointments",
        { clinic_id, doctor_id: role === "doctor" ? doctor_id : undefined }
    );
}

// Получить записи на выбранный диапазон дат
async function fetchSelectedAppointments(startDate, endDate) {
    return await postData(
        role === "doctor" ? "get_selected_appointments_by_doctor_id" : "get_selected_appointments",
        { clinic_id, doctor_id: role === "doctor" ? doctor_id : undefined, start_date: startDate, end_date: endDate }
    );
}

// Проверить доступность времени
async function checkAppointmentAvailability(doctorId, date, duration) {
    const data = await postData("check_availability", { clinic_id, doctor_id: doctorId, date, duration });

    if (data?.isAvailable) {
        saveAppointment();
    } else {
        alert('Выбранное время недоступно для этого врача. Выберите другое время.');
    }
}

// ==================== ЗАПРОСЫ НА ПОЛУЧЕНИЕ ДАННЫХ ====================




// Получить список врачей
async function loadDoctors() {
  const data = await postData("get_doctors", { clinic_id });

  if (!Array.isArray(data?.documents)) {
      console.error("Ошибка загрузки врачей:", data);
      return;
  }

  // Store the doctors list (data.documents) in localStorage
  localStorage.setItem("doctors", JSON.stringify(data.documents));  // Use JSON.stringify to store an array

}



// Пример функции для заполнения списка докторов (для администраторов)
function populateDoctorList() {
  const doctors = JSON.parse(localStorage.getItem("doctors")); // Parse the JSON string to get the array
  
  if (!doctors || !Array.isArray(doctors)) {
    console.error("Список врачей не найден или поврежден.");
    return;
  }

  const doctorSelect = document.getElementById('doctor-select');
  
  doctors.forEach(doctor => {
    const option = document.createElement('option');
    option.value = doctor.id;
    option.textContent = `${doctor.first_name} ${doctor.last_name} (${doctor.specialization})`;
    doctorSelect.appendChild(option);
  });
}


function renderAppointmentsTable(appointments) {
  const tableBody = document.querySelector('#appointments-table tbody'); // Получаем tbody таблицы

  // Очищаем таблицу перед добавлением новых данных
  tableBody.innerHTML = '';

  if (!appointments || appointments.length === 0) {
      const row = document.createElement('tr');
      const cell = document.createElement('td');
      cell.colSpan = 5; // Это объединяет все ячейки в строке
      cell.textContent = 'Нет доступных встреч';
      row.appendChild(cell);
      tableBody.appendChild(row);
      return;
  }

  appointments.forEach(appointment => {
      const row = document.createElement('tr');

      // Время встречи
      const timeCell = document.createElement('td');
      timeCell.textContent = appointment.appointment_time; // Используем правильное поле
      row.appendChild(timeCell);

      // Пациент
      const patientCell = document.createElement('td');
      patientCell.textContent = `${appointment.patient_info.FirstName} ${appointment.patient_info.LastName}` || 'Неизвестен';
      row.appendChild(patientCell);

      // Процедура
      const procedureCell = document.createElement('td');
      procedureCell.textContent = appointment.procedure_name || 'Неизвестна';
      row.appendChild(procedureCell);

      // Статус
      const statusCell = document.createElement('td');
      statusCell.textContent = appointment.status || 'Не указано';
      row.appendChild(statusCell);

      // Действия (например, кнопка для редактирования или удаления встречи)
      const actionsCell = document.createElement('td');
      const editButton = document.createElement('button');
      editButton.textContent = 'Edit';
      editButton.addEventListener('click', () => editAppointment(appointment));
      actionsCell.appendChild(editButton);
      row.appendChild(actionsCell);

      tableBody.appendChild(row);
  });
}

// ==================== ОБНОВЛЕНИЕ РАСПИСАНИЯ ====================
document.addEventListener('DOMContentLoaded', async () => {

    loadDoctors();
    const weekButton = document.getElementById('weekButton');
    const monthButton = document.getElementById('monthButton');

    if (weekButton) {
        weekButton.addEventListener('click', async () => {
            const data = await fetchWeekAppointments();
            renderAppointmentsTable(data);
        });
    }

    if (monthButton) {
        monthButton.addEventListener('click', async () => {
            const data = await fetchMonthAppointments();
            renderAppointmentsTable(data);
        });
    }

    const appointments = await getTodayAppointments();
    renderAppointmentsTable(appointments);

     // Вызов функции для отображения следующего приёма
    displayNextAppointment(appointments);
});
