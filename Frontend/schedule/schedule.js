const doctorId = 2; // Пример doctor_id


// Calendar
document.addEventListener('DOMContentLoaded', () => {
  const calendarContent = document.getElementById("calendar-content");
  const calendarTitle = document.getElementById("calendar-title");
  const prevButton = document.getElementById("prev-period");
  const nextButton = document.getElementById("next-period");

  let currentDate = new Date();
  let currentView = "month";
  let startDate = null;
  let endDate = null;

  const weekDays = ["Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"];

  // Функция запроса записей в диапазоне дат
  function fetchAppointments(start, end) {
    fetch('http://localhost:9091/get_selected_appotiments', {
      method: 'POST',
      headers: {
        'Content-Type': 'application/json'
      },
      body: JSON.stringify({ doctor_id: doctorId, start_date: start, end_date: end })
    })
    .then(response => response.json())
    .then(data => {
      console.log(`Записи с ${start} по ${end}:`, data);
      renderAppointmentsTable(data);
    })
    .catch(error => console.error('Ошибка при получении записей:', error));
  }

  // Функция выбора даты и отправки запроса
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
        fetchAppointments(startDate, endDate);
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

  // Подсветка выбранного диапазона
  function highlightSelectedRange() {
    document.querySelectorAll(".day").forEach(dayDiv => {
      const dayDate = new Date(dayDiv.dataset.date);
      if (startDate && endDate && dayDate >= new Date(startDate) && dayDate <= new Date(endDate)) {
        dayDiv.classList.add("selected");
      }
    });
  }

  // Функция рендера календаря
  function renderCalendar(view = "week") {
    calendarContent.innerHTML = "";

    if (view === "week") {
      const startOfWeek = new Date(currentDate);
      startOfWeek.setDate(currentDate.getDate() - currentDate.getDay());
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
        }

        dayDiv.addEventListener("click", () => selectDate(dayDiv, dayDate));

        calendarContent.appendChild(dayDiv);
      }
    }

    highlightSelectedRange();
  }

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

  renderCalendar(currentView);
});



// // Открытие модального окна для добавления записи на прием
function openAppointmentModal() {
  // Загружаем список врачей, пациентов и процедур
  loadDoctors();
  searchPatient(); //?Harcakana
  loadProcedures();

  //loadPatients();

  document.getElementById("addAppointmentModal").style.display = "block";
}

// Закрытие модального окна
function closeAppointmentModal() {
  document.getElementById("addAppointmentModal").style.display = "none";
}


fetch('http://localhost:9091/get_selected_appotiments', {
  method: 'POST',
  headers: {
    'Content-Type': 'application/json'
  },
  body: JSON.stringify({ doctor_id: doctorId, date: selectedDate }) // Передаём выбранную дату
})


function loadDoctors() {
  fetch('http://localhost:9091/get_doctors', {
      method: 'POST',  // Указываем, что это POST-запрос
      headers: {
          'Content-Type': 'application/json'
      },
      body: JSON.stringify({})  // Передаем тело запроса, если оно нужно (например, пустой объект)
  })
  .then(response => response.json())
  .then(data => {
      let doctorSelect = document.getElementById("doctorSelect");
      data.documents.forEach(doctor => {  // Используем data.documents
          let option = document.createElement("option");
          option.value = doctor.id;
          option.textContent = `${doctor.id} ${doctor.user_name} ${doctor.doctorspecialization} ${doctor.user_phone} ${doctor.user_address}`;
          doctorSelect.appendChild(option);
      });
  })
  .catch(error => {
      console.error('Error:', error);  // Логируем ошибки, если они возникнут
  });
}






// Проверка доступности времени
function checkAppointmentAvailability(doctorId, date, duration) {
  fetch(`http://localhost:9091/check_availability`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ doctorId, date, duration })
  })
  .then(response => response.json())
  .then(data => {
      if (data.isAvailable) {
          // Если доступно, сохраняем
          saveAppointment();
      } else {
          alert('Выбранное время не доступно для этого врача. Пожалуйста, выберите другое время.');
      }
  });
}

function saveAppointment() {
  const doctor_id = document.getElementById("doctorSelect").value;
 
  const patient_id = document.getElementById("patientSelect").value;
 
  const priceInput = document.getElementById("procedurePrice").value;
  const price = priceInput.trim() ? priceInput : "0";
 
  const duration = document.getElementById("procedureDuration").value;
 
  const date = document.getElementById("appointmentDate").value;

  // Получаем значения или ставим дефолтные
  const procedureInput = document.getElementById("procedureName").value;
  const procedure_id = procedureInput.trim() ? procedureInput : "Посещение"; // Default "Посещение"

  const statusInput = document.getElementById("appointmentStatus").value;
  const status = statusInput.trim() ? statusInput : "Запланирован"; // Default "Запланирован"

  fetch('http://localhost:9091/add_appointment', {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ doctor_id, patient_id, procedure_id, price, duration, date, status })
  })
  .then(response => response.json())
  .then(() => {
      alert('Запись на прием успешно сохранена!');
  })
  .catch(error => {
      console.error('Ошибка при сохранении записи:', error);
      alert('Произошла ошибка при сохранении записи.');
  });
}




document.addEventListener('DOMContentLoaded', () => {

  fetch('http://localhost:9091/get_today_appointments', {
    method: 'POST',
    headers: {
      'Content-Type': 'application/json'
    },
    body: JSON.stringify({ doctor_id: doctorId })
  })
  .then(response => response.json())
  .then(data => {
    console.log('Сегодняшние записи:', data);
    renderAppointmentsTable(data);
    showNextAppointment(data);
  })
  .catch(error => console.error('Ошибка при получении записей на сегодня:', error));
});


document.addEventListener('DOMContentLoaded', () => {
  const weekButton = document.getElementById('weekButton'); // Кнопка "Week"
  const monthButton = document.getElementById('monthButton'); // Кнопка "Month"

  // Функция для загрузки еженедельных записей
  function fetchWeekAppointments() {
    fetch('http://localhost:9091/get_week_appotiments', {
      method: 'POST',
      headers: {
        'Content-Type': 'application/json'
      },
      body: JSON.stringify({ doctor_id: doctorId })
    })
    .then(response => response.json())
    .then(data => {
      console.log('Еженедельные записи:', data);
      renderAppointmentsTable(data);
    })
    .catch(error => console.error('Ошибка при получении еженедельных записей:', error));
  }

  // Функция для загрузки ежемесячных записей
  function fetchMonthAppointments() {
    fetch('http://localhost:9091/get_month_appotiments', {
      method: 'POST',
      headers: {
        'Content-Type': 'application/json'
      },
      body: JSON.stringify({ doctor_id: doctorId })
    })
    .then(response => response.json())
    .then(data => {
      console.log('Ежемесячные записи:', data);
      renderAppointmentsTable(data);
    })
    .catch(error => console.error('Ошибка при получении ежемесячных записей:', error));
  }

  // Назначаем обработчики событий кнопкам
  if (weekButton) {
    weekButton.addEventListener('click', fetchWeekAppointments);
  }

  if (monthButton) {
    monthButton.addEventListener('click', fetchMonthAppointments);
  }
});

document.addEventListener('DOMContentLoaded', () => {
  const calendar = document.getElementById('calendar'); // Предположим, у тебя есть элемент с id="calendar"

  function fetchSelectedAppointments(selectedDate) {
    fetch('http://localhost:9091/get_selected_appotiments', {
      method: 'POST',
      headers: {
        'Content-Type': 'application/json'
      },
      body: JSON.stringify({ doctor_id: doctorId, date: selectedDate }) // Передаём выбранную дату
    })
    .then(response => response.json())
    .then(data => {
      console.log('Записи на выбранную дату:', data);
      renderAppointmentsTable(data);
    })
    .catch(error => console.error('Ошибка при получении записей:', error));
  }

  // Привязываем функцию к событию выбора даты в календаре
  if (calendar) {
    calendar.addEventListener('change', (event) => {
      const selectedDate = event.target.value; // Получаем дату из input'а календаря
      fetchSelectedAppointments(selectedDate);
    });
  }
});


// Функция для рендеринга таблицы
function renderAppointmentsTable(appointments) {
  const tableBody = document.querySelector("#appointments-table tbody");
  tableBody.innerHTML = ""; // Очищаем таблицу перед добавлением новых данных

  appointments.forEach(appointment => {
    const row = document.createElement("tr");

    // Время
    const timeCell = document.createElement("td");
    timeCell.textContent = appointment.appointment_time; // Показываем время из ответа
    row.appendChild(timeCell);

    // Пациент (имя + фамилия)
    const patientCell = document.createElement("td");
    const patientLink = document.createElement("a");
    patientLink.href = `./showpatients.html?id=${appointment.appointment_id}`; // Добавляем ID записи в ссылку
    patientLink.textContent = `${appointment.patient_info.first_name} ${appointment.patient_info.last_name}`;
    patientCell.appendChild(patientLink);
    row.appendChild(patientCell);

    // Процедура (по умолчанию "Посещение")
    const procedureCell = document.createElement("td");
    procedureCell.textContent = appointment.procedure_name?.trim() ? appointment.procedure_name : "Посещение";
    row.appendChild(procedureCell);

    // Статус (по умолчанию "Запланирован")
    const statusCell = document.createElement("td");
    const status = appointment.status?.trim() ? appointment.status : "Запланирован";
    statusCell.className = `status ${status.toLowerCase()}`;
    statusCell.textContent = status;
    row.appendChild(statusCell);

    // Действия (кнопка "View details")
    const actionsCell = document.createElement("td");
    const viewButton = document.createElement("button");
    viewButton.textContent = "View details";
    viewButton.onclick = () => viewAppointmentDetails(appointment.appointment_id);
    actionsCell.appendChild(viewButton);
    row.appendChild(actionsCell);

    // Добавляем строку в таблицу
    tableBody.appendChild(row);
  });
}


// Функция отображения следующего приёма
function showNextAppointment(appointments) {
  const notificationMessage = document.getElementById("notification-message");

  // Фильтруем будущие приёмы (если есть)
  const now = new Date();
  const upcomingAppointments = appointments.filter(appointment => {
    const appointmentTime = new Date(`2025-01-30T${appointment.appointment_time}`); // Подставляем текущую дату
    return appointmentTime > now;
  });

  // Если есть будущие приёмы — находим ближайший
  if (upcomingAppointments.length > 0) {
    upcomingAppointments.sort((a, b) => new Date(`2025-01-30T${a.appointment_time}`) - new Date(`2025-01-30T${b.appointment_time}`));
    const nextAppointment = upcomingAppointments[0];
    notificationMessage.textContent = `Upcoming Procedure: ${nextAppointment.procedure_name} at ${nextAppointment.appointment_time}`;
  } else {
    notificationMessage.textContent = "No upcoming procedures for today.";
  }
}

// Функция обработки клика по "View details"
function viewAppointmentDetails(appointmentId) {
  // Здесь можно добавить переход на страницу с деталями
  window.location.href = `../Pacient/showpatients.html?id=${appointmentId}`;
}

// Search patient

// Функция для поиска пациента по введенным данным
function searchPatient() {
  // Получаем значения для поиска
  const firstName = document.getElementById("firstName").value;
  const lastName = document.getElementById("lastName").value;
  const middleName = document.getElementById("middleName").value;
  const phone = document.getElementById("phone").value;

  // Отправляем запрос на сервер
  fetch('http://localhost:9091/Search_Patient', {
      method: 'POST',
      headers: {
          'Content-Type': 'application/json'
      },
      body: JSON.stringify({
          FirstName: firstName,
          LastName: lastName,
          MiddleName: middleName,
          Phone: phone
      })
  })
  .then(response => response.json())
  .then(data => {
      // Отображаем результаты поиска
      displaySearchResults(data);
  })
  .catch(error => {
      console.error('Error:', error);
  });
}

// Функция для отображения найденных пациентов
function displaySearchResults(data) {
  const patientSelect = document.getElementById("patientSelect");
  patientSelect.innerHTML = '';  // Очистить предыдущие результаты

  if (data.message || data.error) {
      alert(data.message || data.error);  // Покажем сообщение, если пациентов не найдено
      return;
  }

  // Добавляем найденных пациентов в выпадающий список
  data.forEach(patient => {
      let option = document.createElement("option");
      option.value = patient.id;
      option.textContent = `${patient.FirstName} ${patient.LastName} ${patient.MiddleName} ${patient.Phone}`;
      patientSelect.appendChild(option);
  });
}

// Функция для сохранения выбранного пациента на фронтенде
function saveSelectedPatient() {
  const patientSelect = document.getElementById("patientSelect");
  const selectedPatientId = patientSelect.value;

  // Сохраняем данные пациента в глобальную переменную или состояние
  const selectedPatient = {
      id: selectedPatientId,
      name: patientSelect.options[patientSelect.selectedIndex].text
  };

  console.log("Selected Patient:", selectedPatient);
  // Здесь можно сохранить выбранного пациента в глобальном состоянии, например, в localStorage, или в другом месте
}


function loadProcedures() {
  fetch('http://localhost:9091/get_procedures_type', {
      method: 'POST',
      headers: {
          'Content-Type': 'application/json'
      },
      body: JSON.stringify({})  // Отправляем пустой JSON
  })
  .then(response => response.json())
  .then(data => {
      console.log("Полученные процедуры:", data);

      if (!Array.isArray(data)) {
          throw new Error("Ошибка: сервер вернул не массив!");
      }

      let procedureSelect = document.getElementById("procedureSelect");
      let priceInput = document.getElementById("procedurePrice");
      let durationInput = document.getElementById("procedureDuration");

      procedureSelect.innerHTML = ""; // Очищаем select перед добавлением новых опций

      let proceduresMap = new Map(); // Сохраняем процедуры для быстрого доступа

      // Флаг для проверки, найден ли id = 1
      let isDefaultSet = false;

      data.forEach(procedure => {
          let option = document.createElement("option");
          option.value = procedure.id;
          option.textContent = `${procedure.name}`;
          procedureSelect.appendChild(option);

          proceduresMap.set(procedure.id, { ...procedure }); // Сохраняем копию объекта

          // Устанавливаем значение по умолчанию, если id = 1
          if (procedure.id === 1 && !isDefaultSet) {
              procedureSelect.value = procedure.id;  // Устанавливаем выбранное значение
              priceInput.value = procedure.price;    // Устанавливаем цену по умолчанию
              durationInput.value = procedure.duration_minutes;
              isDefaultSet = true;
          }
      });

      // Обработчик изменения выбора процедуры
      procedureSelect.addEventListener('change', function() {
          const selectedProcedure = proceduresMap.get(Number(procedureSelect.value));
          if (selectedProcedure) {
              priceInput.value = selectedProcedure.price;  // Обновляем цену
              durationInput.value = selectedProcedure.duration_minutes;  // Обновляем длительность
          }
      });

      // Обработчик изменения цены
      priceInput.addEventListener('input', function() {
          const selectedProcedure = proceduresMap.get(Number(procedureSelect.value));
          if (selectedProcedure) {
              selectedProcedure.price = parseFloat(priceInput.value) || 0;  // Обновляем цену в объекте
          }
      });

      // Обработчик изменения длительности
      durationInput.addEventListener('input', function() {
          const selectedProcedure = proceduresMap.get(Number(procedureSelect.value));
          if (selectedProcedure) {
              selectedProcedure.duration_minutes = parseInt(durationInput.value) || 0;  // Обновляем длительность
          }
      });

  })
  .catch(error => console.error("Ошибка загрузки процедур:", error));
}



// Функция для сохранения процедуры
function saveProcedure(doctorId, patientId) {
  let procedureSelect = document.getElementById("procedureSelect");
  let priceInput = document.getElementById("procedurePrice");

  let selectedProcedure = procedures.find(p => p.id == procedureSelect.value);
  let price = priceInput.value ? parseFloat(priceInput.value) : selectedProcedure.price;

  let requestData = {
      doctor_id: doctorId,
      patient_id: patientId,
      procedure_id: selectedProcedure.id,
      price: price
  };

  fetch("http://localhost:9091/set_procedure", {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify(requestData)
  })
  .then(response => response.json())
  .then(data => alert(data.message))
  .catch(error => console.error("Ошибка при сохранении процедуры:", error));
}
