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

// Функция для перехода к созданию курса
function navigateToCourse() {
  alert("Переход к созданию курса");
}

// Функция для возврата назад
function goBack() {
  window.location.href = 'Course.html';
}


// Функция для показа определенной секции
function showSection(sectionId) {
  // Проверяем, нужно ли скрывать фреймы и секции
  if (sectionId !== 'Time') {
    // Скрываем все секции
    document.querySelectorAll('.section').forEach(function (section) {
      section.classList.add('hidden');
    });

    // Скрываем фреймы
    const topFrame = document.getElementById('top-frame');
    const bottomFrame = document.getElementById('bottom-frame');
    if (topFrame) topFrame.classList.add('hidden');
    if (bottomFrame) bottomFrame.classList.add('hidden');
  }

  // Показываем выбранную секцию
  const targetSection = document.getElementById(sectionId);
  if (targetSection) {
    targetSection.classList.remove('hidden');

    // Если открывается секция "Time", показываем календарь
    if (sectionId === 'Time') {
      showCalendar(); // Показываем календарь
    }
  } else {
    console.error(`Секция с ID "${sectionId}" не найдена.`);
  }
}





// Обработчик кнопки показа календаря
showCalendarButton.addEventListener('click', () => {
  showCalendar();
});

// Вернуться к календарю
document.getElementById('back-to-calendar').addEventListener('click', () => {
  timeContainer.classList.add('hidden');
  calendarContainer.classList.remove('hidden');
});

// Генерация календаря
const calendarDates = document.getElementById('calendar-dates');
const monthYear = document.getElementById('month-year');
let currentDate = new Date();

function renderCalendar(date) {
  
  const year = date.getFullYear();
  const month = date.getMonth();
  const firstDayOfMonth = new Date(year, month, 1).getDay();
  const lastDateOfMonth = new Date(year, month + 1, 0).getDate();

  monthYear.textContent = date.toLocaleString('en-US', { month: 'long', year: 'numeric' });

  calendarDates.innerHTML = '';

  // Добавление пустых ячеек
  for (let i = 0; i < firstDayOfMonth; i++) {
    const emptyDate = document.createElement('div');
    emptyDate.classList.add('empty-date');
    calendarDates.appendChild(emptyDate);
  }

  // Добавление дат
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

function showTimeSelection(date) {
  calendarContainer.classList.add('hidden');
  timeContainer.classList.remove('hidden');
  selectedDateElement.textContent = `Выбранная дата: ${date.toDateString()}`;
  renderTimeSlots();
}

overlay.addEventListener('click', () => {
  // Закрываем модальные окна и убираем затемнение
  calendarContainer.classList.add('hidden');
  timeContainer.classList.add('hidden');
  overlay.style.display = 'none';
});




// Генерация временных слотов
function renderTimeSlots() {
  const duration = parseInt(durationSelect.value, 10) || 30; // Длительность по умолчанию - 30 минут
  const startTime = 0; // начало в 00:00
  const endTime = 1440; // конец в 24:00 (24 * 60 минут)
  timeSlots.innerHTML = '';

  for (let time = startTime; time < endTime; time += duration) {
    const hours = Math.floor(time / 60);
    const minutes = time % 60;
    const timeString = `${hours.toString().padStart(2, '0')}:${minutes.toString().padStart(2, '0')}`;

    const timeButton = document.createElement('button');
    timeButton.textContent = timeString;
    timeButton.classList.add('time-button');
    timeButton.addEventListener('click', () => {
      alert(`Вы выбрали: ${selectedDate.toDateString()} в ${timeString}`);
    });

    timeSlots.appendChild(timeButton);
  }
}

// Генерация временных слотов при изменении продолжительности
durationSelect.addEventListener('change', renderTimeSlots);

// Инициализация календаря
function showCalendar() {
  renderCalendar(new Date());
  calendarContainer.classList.remove('hidden'); // Показываем календарь
  timeContainer.classList.add('hidden'); // Скрываем выбор времени
  overlay.style.display = 'block'; // Включаем затемнение
}
// Первичная загрузка календаря
showCalendar();