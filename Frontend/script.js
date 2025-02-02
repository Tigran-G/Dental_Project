document.addEventListener('DOMContentLoaded', function () {
    // Открытие и закрытие бокового меню
    const sidebarToggleBtn = document.querySelector('.sidebar-toggle');
    const sidebar = document.querySelector('.sidebar');

    if (sidebarToggleBtn) {
        sidebarToggleBtn.addEventListener('click', () => {
            sidebar.classList.toggle('collapsed');
        });
    }

    // Добавление нового пациента
    const addPatientBtn = document.querySelector('.add-patient-btn');
    if (addPatientBtn) {
        addPatientBtn.addEventListener('click', function () {
            const newPatient = prompt('Введите имя нового пациента:');
            if (newPatient) {
                showNotification(`Пациент ${newPatient} добавлен!`, 'success');
            } else {
                showNotification('Ошибка: Имя пациента не введено.', 'error');
            }
        });
    }

    // Обработка кнопок "Просмотр"
    const viewButtons = document.querySelectorAll('.view-btn');
    viewButtons.forEach((button) => {
        button.addEventListener('click', function () {
            const patientName = this.closest('.patient').querySelector('.name').textContent;
            window.location.href = `patient-details.html?name=${encodeURIComponent(patientName)}`;
        });
    });

    // Инициализация календаря
    const calendarEl = document.getElementById('calendar');
    if (calendarEl) {
        var calendar = new FullCalendar.Calendar(calendarEl, {
            initialView: 'dayGridMonth',
            locale: 'ru',
            headerToolbar: {
                left: 'prev,next today',
                center: 'title',
                right: 'dayGridMonth,timeGridWeek,timeGridDay'
            },
            events: [
                { title: 'Встреча с пациентом', start: '2024-12-05' },
                { title: 'Консультация', start: '2024-12-10' },
                { title: 'Запись на процедуру', start: '2024-12-15' }
            ]
        });
        calendar.render();
    }

    // Данные для расписания стоматолога на сегодня
    const schedule = [
        { time: '09:00', patient: 'Иванов И.И.', record: 'Консультация' },
        { time: '10:00', patient: 'Петров П.П.', record: 'Профилактика' },
        { time: '11:00', patient: 'Сидоров С.С.', record: 'Чистка зубов' },
        { time: '13:00', patient: 'Андреева А.А.', record: 'Лечение зуба' },
        { time: '15:00', patient: 'Михайлов М.М.', record: 'Пломбировка' },
        // Дополните расписание по мере необходимости
    ];

    // Функция для отображения расписания
    const scheduleBody = document.getElementById('scheduleBody');
    schedule.forEach(item => {
        const row = document.createElement('tr');
        row.innerHTML = `<td>${item.time}</td><td>${item.patient}</td><td>${item.record}</td>`;
        scheduleBody.appendChild(row);
    });
});



// Уведомления
function showNotification(message, type = 'success') {
    const notification = document.createElement('div');
    notification.classList.add('notification');
    notification.classList.add(type === 'error' ? 'error' : 'success');
    notification.textContent = message;

    document.body.appendChild(notification);

    setTimeout(() => {
        notification.remove();
    }, 3000);
}
let canvas, ctx, image;
let isDrawing = false;
let lastX = 0, lastY = 0;
let strokes = []; // Массив для хранения всех штрихов
let currentStroke = []; // Текущий штрих (массив линий)
let currentColor = '#000000';

// Предварительный просмотр изображения
function previewImage(event) {
    const reader = new FileReader();
    reader.onload = function() {
        image = new Image();
        image.onload = function() {
            canvas = document.getElementById("canvas");
            ctx = canvas.getContext("2d");

            canvas.width = image.width;
            canvas.height = image.height;

            drawImageWithStrokes();
            document.querySelector('.canvas-container').style.display = 'block';

            canvas.addEventListener("mousedown", startDrawing);
            canvas.addEventListener("mousemove", draw);
            canvas.addEventListener("mouseup", stopDrawing);
            canvas.addEventListener("mouseout", stopDrawing);
        };
        image.src = reader.result;
    };
    reader.readAsDataURL(event.target.files[0]);
}

// Начало рисования
function startDrawing(e) {
    isDrawing = true;
    currentStroke = []; // Начинаем новый штрих
    [lastX, lastY] = getMouseCoords(e);
}

// Получение координат мыши
function getMouseCoords(e) {
    const rect = canvas.getBoundingClientRect();
    const x = (e.clientX - rect.left) * (canvas.width / rect.width);
    const y = (e.clientY - rect.top) * (canvas.height / rect.height);
    return [x, y];
}

// Рисование
function draw(e) {
    if (!isDrawing) return;
    const [x, y] = getMouseCoords(e);

    ctx.beginPath();
    ctx.moveTo(lastX, lastY);
    ctx.lineTo(x, y);
    ctx.strokeStyle = currentColor;
    ctx.lineWidth = 2;
    ctx.stroke();

    // Добавляем линию в текущий штрих
    currentStroke.push({ x1: lastX, y1: lastY, x2: x, y2: y, color: currentColor });
    [lastX, lastY] = [x, y];
}

// Остановка рисования
function stopDrawing() {
    if (isDrawing) {
        isDrawing = false;
        if (currentStroke.length > 0) {
            strokes.push(currentStroke); // Добавляем текущий штрих в общий массив
        }
    }
}

// Очистить canvas
function clearCanvas() {
    ctx.clearRect(0, 0, canvas.width, canvas.height);
    drawImageWithStrokes();
    strokes = [];
}

// Очистить последний штрих
function clearLastStroke() {
    if (strokes.length > 0) {
        strokes.pop(); // Удаляем последний штрих
        drawImageWithStrokes();
    }
}

// Перерисовка изображения и всех штрихов
function drawImageWithStrokes() {
    ctx.clearRect(0, 0, canvas.width, canvas.height);
    ctx.drawImage(image, 0, 0);
    redrawStrokes();
}

// Перерисовка всех линий
function redrawStrokes() {
    strokes.forEach(stroke => {
        stroke.forEach(line => {
            ctx.beginPath();
            ctx.moveTo(line.x1, line.y1);
            ctx.lineTo(line.x2, line.y2);
            ctx.strokeStyle = line.color;
            ctx.lineWidth = 2;
            ctx.stroke();
        });
    });
}

// Изменить цвет линии
function changeColor(event) {
    currentColor = event.target.value;
}

// Сохранить изображение
function saveImage() {
    const dataURL = canvas.toDataURL("image/png");
    const link = document.createElement('a');
    link.download = 'edited_image.png';
    link.href = dataURL;
    link.click();
}


//
const currentDay = document.getElementById('currentDay');
const monthYear = document.getElementById('monthYear');
const calendarDays = document.getElementById('calendarDays');
const prevMonth = document.getElementById('prevMonth');
const nextMonth = document.getElementById('nextMonth');

let currentDate = new Date();

function renderCalendar() {
  calendarDays.innerHTML = '';
  const year = currentDate.getFullYear();
  const month = currentDate.getMonth();
  const today = new Date();

  currentDay.textContent = currentDate.toLocaleDateString('en-US', {
    weekday: 'long',
    day: 'numeric',
    year: 'numeric',
    month: 'long',
  });

  monthYear.textContent = currentDate.toLocaleDateString('en-US', { month: 'long', year: 'numeric' });

  const firstDayIndex = new Date(year, month, 1).getDay();
  const lastDate = new Date(year, month + 1, 0).getDate();
  const prevLastDate = new Date(year, month, 0).getDate();

  // Add empty cells for the previous month's days
  for (let i = firstDayIndex; i > 0; i--) {
    const dayCell = document.createElement('div');
    dayCell.classList.add('day', 'empty');
    dayCell.textContent = prevLastDate - i + 1;
    calendarDays.appendChild(dayCell);
  }

  // Add current month's days
  for (let date = 1; date <= lastDate; date++) {
    const dayCell = document.createElement('div');
    dayCell.textContent = date;
    dayCell.classList.add('day');
    if (
      date === today.getDate() &&
      month === today.getMonth() &&
      year === today.getFullYear()
    ) {
      dayCell.classList.add('today');
    }
    calendarDays.appendChild(dayCell);
  }
}

prevMonth.addEventListener('click', () => {
  currentDate.setMonth(currentDate.getMonth() - 1);
  renderCalendar();
});

nextMonth.addEventListener('click', () => {
  currentDate.setMonth(currentDate.getMonth() + 1);
  renderCalendar();
});

renderCalendar();

function showSection(sectionId) {
    const sections = document.querySelectorAll('.section');
    sections.forEach(section => section.classList.add('hidden'));
    document.getElementById(sectionId).classList.remove('hidden');
}

document.addEventListener("DOMContentLoaded", () => {
  const savedClinicInfo = localStorage.getItem("clinicInfo");
  console.log("Clinica INfo = ",savedClinicInfo);
  
  if (savedClinicInfo) {
      const clinicInfo = JSON.parse(savedClinicInfo); // Парсим строку обратно в объект

    const clinicNameElement = document.getElementById("clinic-name");
    if (clinicInfo.clinicName && clinicNameElement) {
      clinicNameElement.textContent = clinicInfo.clinicName; // Устанавливаем название клиники
    }
  } else {
    console.warn("Информация о клинике не найдена в localStorage.");
  }
});