const doctor_id = 1;

const showCalendarButton = document.getElementById('show-calendar');
const calendarContainer = document.getElementById('calendar-container');
const timeContainer = document.getElementById('time-container');
const selectedDateElement = document.getElementById('selected-date');
const timeSlots = document.getElementById('time-slots');
const durationSelect = document.getElementById('duration');
const overlay = document.getElementById('overlay');
let selectedDate = null;

// Функция для возврата в главное меню
function goBackToMainMenu() {
  window.location.href = '../index.html';
}

// Функция для возврата назад
function goBack() {
  window.location.href = 'Course.html';
}

// Функция для показа секции
function showSection(sectionId) {
  document.querySelectorAll('.section').forEach(section => section.classList.add('hidden'));

  const targetSection = document.getElementById(sectionId);
  if (targetSection) {
    targetSection.classList.remove('hidden');

    if (sectionId === 'Time') {
      showCalendar();
    }
  } else {
    console.error(`Секция с ID "${sectionId}" не найдена.`);
  }
}

// Обработчик кнопки показа календаря
showCalendarButton.addEventListener('click', showCalendar);

// Вернуться к календарю
document.getElementById('back-to-calendar').addEventListener('click', () => {
  timeContainer.classList.add('hidden');
  calendarContainer.classList.remove('hidden');
});

// Генерация календаря
const calendarDates = document.getElementById('calendar-dates');
const monthYear = document.getElementById('month-year');
let currentDate = new Date();

// Генерация календаря
function renderCalendar(date) {
  const year = date.getFullYear();
  const month = date.getMonth();
  const firstDayOfMonth = (new Date(year, month, 1).getDay() + 6) % 7; // Смещение для начала с понедельника
  const lastDateOfMonth = new Date(year, month + 1, 0).getDate();

  monthYear.textContent = date.toLocaleString('ru-RU', { month: 'long', year: 'numeric' });
  calendarDates.innerHTML = '';

  for (let i = 0; i < firstDayOfMonth; i++) {
    const emptyDate = document.createElement('div');
    emptyDate.classList.add('empty-date');
    calendarDates.appendChild(emptyDate);
  }

  for (let i = 1; i <= lastDateOfMonth; i++) {
    const dateElement = document.createElement('div');
    dateElement.textContent = i;
    dateElement.classList.add('date');
    dateElement.addEventListener('click', () => {
      selectedDate = new Date(year, month, i);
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

function setAppointmentTime(date, time) {
  if (!date || !time) {
    console.error("Ошибка: Дата или время не выбраны!");
    return;
  }

  const selectedTime = `${date.toLocaleDateString('ru-RU')} ${time}`;
  const appointmentTimeElement = document.getElementById('selected-appointment-time');

  if (!appointmentTimeElement) {
    console.error("Элемент #selected-appointment-time не найден!");
    return;
  }

  // Обновляем выбранное время в модальном окне
  appointmentTimeElement.textContent = `Выбрано: ${selectedTime}`;
  appointmentTimeElement.dataset.datetime = selectedTime;

  console.log("Выбранное время:", selectedTime);

  // Закрываем выбор времени и возвращаем модальное окно
  document.getElementById('time-container').classList.add('hidden');
  document.getElementById('overlay').classList.add('hidden');

  // Показать обратно окно назначения встречи
  document.getElementById('appointment-modal').classList.remove('hidden');
}


function openCalendarFromModal() {
  console.log("Кнопка 'Время' в модальном окне нажата");

  // Закрываем модальное окно, чтобы не мешало
  document.getElementById('appointment-modal').classList.add('hidden');

  // Показываем выбор даты и времени
  showSection('Time');
}


// Открытие модального окна назначения встречи
function openAppointmentModal() {
  const modal = document.getElementById("appointment-modal");
  modal.classList.add("visible"); // Показываем окно

  const procedureSelect = document.getElementById("procedure-select");
  procedureSelect.innerHTML = "";

  let storedProcedures = JSON.parse(localStorage.getItem("selectedProcedures") || "[]");

  if (!Array.isArray(storedProcedures)) storedProcedures = [];

  if (storedProcedures.length === 0) {
    alert("Нет доступных процедур.");
    return;
  }

  storedProcedures.forEach(proc => {
    proc.tooth_numbers.forEach(tooth => {
      const option = document.createElement("option");
      option.value = JSON.stringify({ procedure_id: proc.procedure_id, tooth_number: tooth });
      option.textContent = `Процедура: ${proc.procedure_name} (${proc.category}) | Зуб: ${tooth} | Цена: ${proc.price} | Длительность: ${proc.duration} мин | Описание: ${proc.description}`;
      procedureSelect.appendChild(option);
      procedureSelect.addEventListener("change", function() {
        const selectedOption = this.options[this.selectedIndex].text;
        const parts = selectedOption.split('|'); // Разбиваем строку по "|"
    
        document.getElementById('procedure-name').textContent = parts[0]?.trim() || 'Не указано';
        document.getElementById('tooth_number').textContent = parts[1]?.trim() || 'Не указано';
        document.getElementById('procedure-price').placeholder = parts[2]?.trim() || '...';
        document.getElementById('procedure-duration').placeholder = parts[3]?.trim() || '...';
        document.getElementById('procedure-description').placeholder = parts[4]?.trim() || 'Не указано';
    });
    
    });
  });

  modal.classList.remove("hidden");
}



// Закрытие модального окна
// function closeAppointmentModal() {
//   document.getElementById('appointment-modal').classList.add('hidden');
//     modal.classList.remove('visible');  // Убираем класс 'visible', если он был 
// }
function closeAppointmentModal() {
  const modal = document.getElementById('appointment-modal');
  modal.classList.add('hidden');
  modal.classList.remove('visible');
}



async function saveAppointment(event) {
  event.preventDefault(); // Предотвращает изменение URL

  const urlParams = new URLSearchParams(window.location.search);
  const patientId = Number(urlParams.get('id'));
  const Course_Create_Date = new Date().toISOString().split('T')[0];
  const Course_End_Date = new Date().toISOString().split('T')[0];


  const procedureData = JSON.parse(document.getElementById('procedure-select').value);
  const selectedTime = document.getElementById('selected-appointment-time').dataset.datetime;
  const tooth_id = Number(procedureData.tooth_number);
  const current_price = Number(document.getElementById('procedure-price').value);
  const current_duration_minutes =Number(document.getElementById('procedure-duration').value);
  const notes = document.getElementById('procedure-description').value;

  console.log("Information:",
    "\nPatient ID:", patientId,
    "\nCourse Create Date:", Course_Create_Date,
    "\nProcedure Type ID:", procedureData.procedure_id,
    "\nSelected Time:", selectedTime,
    "\nTooth ID:", tooth_id,
    "\nCurrent Price:", current_price,
    "\nDuration:", current_duration_minutes,
    "\nNotes:", notes);

  if (!procedureData.procedure_id || !selectedTime) {
    alert("Выберите процедуру и укажите дату/время.");
    return;
  }

  const requestBody = {
    doctor_id: doctor_id,
    patient_id: patientId,
    procedure_type_id: Number(procedureData.procedure_id),
    datetime: selectedTime,
    tooth_id: tooth_id,
    current_price: current_price,
    duration_minutes: current_duration_minutes,
    notes: notes,
    start_date: Course_Create_Date,
    end_date: Course_End_Date,
  };


  try {
  
      console.log(requestBody);
      
      const response = await fetch("http://localhost:9091/Create_course_and_appoitment", {
          method: "POST",
          headers: {
              "Content-Type": "application/json",
          },
          body: JSON.stringify(requestBody),
      });

      if (response.ok) {
          const data = await response.json();
          if (data.status === "success") {
              alert("Пользователь успешно добавлен!");
          } else {
              console.error("Ошибка сервера:", data.message);
              alert(`Ошибка: ${data.message}`);
          }
      } else {
          console.error("Ошибка запроса:", response.status);
          alert(`Ошибка сервера: ${response.status}`);
      }
    } catch (error) {
        console.error("Ошибка запроса:", error);
        alert("Произошла ошибка. Попробуйте снова.");
    }


  // let appointments = JSON.parse(localStorage.getItem('appointments')) || [];
  // appointments.push(appointment);
  // localStorage.setItem('appointments', JSON.stringify(appointments));

  alert("Встреча назначена!");
  closeAppointmentModal();
}



// Инициализация календаря
function showCalendar() {
  renderCalendar(new Date());
  calendarContainer.classList.remove('hidden');
  timeContainer.classList.add('hidden');
  overlay.classList.remove('hidden');
}
