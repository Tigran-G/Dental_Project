const savedClinicInfo = localStorage.getItem("clinicInfo");
const clinic_id = Number(localStorage.getItem("clinic_id"));
const doctor_id = localStorage.getItem("doctor_id");
const role = localStorage.getItem("role");
const url = 'http://localhost:9091';



document.addEventListener('DOMContentLoaded', function () {
    console.log("Clinica Info = ", savedClinicInfo);
    console.log("User Role  = ", role);
    console.log("Clinica ID = ", clinic_id);
    console.log("Doctor ID  = ", doctor_id);

    if (savedClinicInfo) {
        const clinicInfo = JSON.parse(savedClinicInfo);
        const clinicNameElement = document.getElementById("clinic-name");
        if (clinicInfo.name && clinicNameElement) {
            clinicNameElement.textContent = clinicInfo.name;
        }
    } else {
        console.warn("Информация о клинике не найдена в localStorage.");
    }

    // -------------------- Открытие и закрытие бокового меню --------------------
    const sidebarToggleBtn = document.querySelector('.sidebar-toggle');
    const sidebar = document.querySelector('.sidebar');

    if (sidebarToggleBtn && sidebar) {
        sidebarToggleBtn.addEventListener('click', () => {
            sidebar.classList.toggle('collapsed');
        });
    }

    // -------------------- Обработка кнопок "Просмотр" --------------------
    const viewButtons = document.querySelectorAll('.view-btn');
    viewButtons.forEach((button) => {
        button.addEventListener('click', function () {
            const patientName = this.closest('.patient').querySelector('.name').textContent;
            window.location.href = `patient-details.html?name=${encodeURIComponent(patientName)}`;
        });
    });

    // -------------------- Инициализация календаря --------------------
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

    // -------------------- Рендеринг расписания врача --------------------
    const schedule = [
        { time: '09:00', patient: 'Иванов И.И.', record: 'Консультация' },
        { time: '10:00', patient: 'Петров П.П.', record: 'Профилактика' },
        { time: '11:00', patient: 'Сидоров С.С.', record: 'Чистка зубов' },
        { time: '13:00', patient: 'Андреева А.А.', record: 'Лечение зуба' },
        { time: '15:00', patient: 'Михайлов М.М.', record: 'Пломбировка' },
    ];

    const scheduleBody = document.getElementById('scheduleBody');
    if (scheduleBody) {
        schedule.forEach(item => {
            const row = document.createElement('tr');
            row.innerHTML = `<td>${item.time}</td><td>${item.patient}</td><td>${item.record}</td>`;
            scheduleBody.appendChild(row);
        });
    }

    // -------------------- Календарь --------------------
    const currentDay = document.getElementById('currentDay');
    const monthYear = document.getElementById('monthYear');
    const calendarDays = document.getElementById('calendarDays');
    const prevMonth = document.getElementById('prevMonth');
    const nextMonth = document.getElementById('nextMonth');

    if (currentDay && monthYear && calendarDays && prevMonth && nextMonth) {
        let currentDate = new Date();

        function renderCalendar() {
            calendarDays.innerHTML = '';
            const year = currentDate.getFullYear();
            const month = currentDate.getMonth();
            const today = new Date();

            currentDay.textContent = today.toLocaleDateString('ru-RU', {
                weekday: 'long',
                day: 'numeric',
                year: 'numeric',
                month: 'long',
            });

            monthYear.textContent = currentDate.toLocaleDateString('ru-RU', { month: 'long', year: 'numeric' });

            const firstDayOfMonth = new Date(year, month, 1);
            const firstDayIndex = (firstDayOfMonth.getDay() + 6) % 7;
            const lastDate = new Date(year, month + 1, 0).getDate();
            const prevLastDate = new Date(year, month, 0).getDate();

            for (let i = firstDayIndex; i > 0; i--) {
                const dayCell = document.createElement('div');
                dayCell.classList.add('day', 'empty');
                dayCell.textContent = prevLastDate - i + 1;
                calendarDays.appendChild(dayCell);
            }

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
    }
    loadDashboardData();
});

// -------------------- Уведомления --------------------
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

// -------------------- AJAX-запросы к API --------------------
async function postData(endpoint, data) {
    console.log(`Отправка запроса: ${endpoint}`, data);
    try {
        const response = await fetch(`${url}/${endpoint}`, {
            method: "POST",
            headers: {
                "Content-Type": "application/json"
            },
            body: JSON.stringify(data)
        });
        const result = await response.json();
        console.log(`Ответ от сервера (${endpoint}):`, result);
        return result;
    } catch (error) {
        console.error(`Ошибка в запросе (${endpoint}):`, error);
        return null;
    }
}
async function getTodayAppointments() {
    return await postData(
        role === "doctor" ? "get_today_appointments_by_doctor_id" : "get_today_appointments",
        { clinic_id: clinic_id, doctor_id: doctor_id || undefined }
    );
}

async function getFinancialOperations() {
    return await postData(
        role === "doctor" ? "get_financial_operations_by_doctor_id" : "get_financial_operations",
        { clinic_id: clinic_id, doctor_id: doctor_id || undefined }
    );
}

async function getNotifications() {
    return await postData(
        role === "doctor" ? "get_notifications_by_doctor_id" : "get_notifications",
        { clinic_id: clinic_id, doctor_id: doctor_id || undefined }
    );
}

async function getStats() {
    return await postData(
        role === "doctor" ? "get_stats_by_doctor_id" : "get_stats",
        { clinic_id: clinic_id, doctor_id: doctor_id || undefined }
    );
}

async function getDoctors() {
    // Проверяем, есть ли уже сохранённые врачи в localStorage
    const cachedDoctors = localStorage.getItem("doctors");
    if (cachedDoctors) {
        console.log("Загружаем врачей из localStorage");
        return JSON.parse(cachedDoctors);
    }

    // Если врачей нет в localStorage, делаем запрос к серверу
    console.log("Запрашиваем врачей с сервера");
    const doctors = await postData(
        role === "doctor" ? "get_doctor_by_id" : "get_doctors",
        { clinic_id: clinic_id, doctor_id: doctor_id || undefined }
    );
    
    if (doctors && doctors.data) {
        localStorage.setItem("doctors", JSON.stringify(doctors)); // Сохраняем в localStorage
    }
    
    return doctors;
}


async function loadDashboardData() {
    if (!clinic_id) {
        console.error("Ошибка: clinic_id отсутствует!");
        showNotification("Ошибка: clinic_id отсутствует", "error");
        return;
    }

    try {
        const [appointments, financials, notifications, stats, doctors] = await Promise.all([
            getTodayAppointments(),
            getFinancialOperations(),
            getNotifications(),
            getStats(),
            getDoctors()
        ]);

        // 📝 Расписание
        $("#appointments-count").text(appointments ? appointments.count : "Ошибка");
        $("#scheduleBody").empty();
        if (appointments && appointments.data) {
            appointments.data.forEach(app => {
                $("#scheduleBody").append(`<tr><td>${app.time}</td><td>${app.patient_name}</td><td>${app.description}</td></tr>`);
            });
        }

        // 💰 Финансы
        $("#monthly-revenue").text(financials ? `$${financials.monthly}` : "Ошибка");

        // 🔔 Уведомления
        if (notifications && notifications.data) {
            $(".notifications ul").empty();
            notifications.data.forEach(notif => {
                $(".notifications ul").append(`<li>${notif.message}</li>`);
            });
        }

        // 📊 Статистика
        console.log("Статистика:", stats);


        if (role === "admin" && doctors && doctors.data) {
            const doctorsList = document.getElementById("doctorsList");
            if (doctorsList) {
                doctorsList.innerHTML = ""; // Очищаем перед добавлением
                doctors.data.forEach(doctor => {
                    const doctorItem = document.createElement("li");
                    doctorItem.textContent = `${doctor.name} (${doctor.specialty})`;
                    doctorsList.appendChild(doctorItem);
                });
            }
        }
    } catch (error) {
        console.error("Ошибка при загрузке данных:", error);
    }
}
