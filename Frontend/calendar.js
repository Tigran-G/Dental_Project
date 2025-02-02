document.addEventListener('DOMContentLoaded', function () {
    const calendarEl = document.getElementById('calendar');

    if (calendarEl) {
        const calendar = new FullCalendar.Calendar(calendarEl, {
            initialView: 'dayGridMonth',
            headerToolbar: {
                left: 'prev,next today',
                center: 'title',
                right: 'dayGridMonth,timeGridWeek,timeGridDay'
            },
            locale: 'ru', // Устанавливаем русский язык
            events: [
                {
                    title: 'Запись на прием',
                    start: '2024-12-05',
                    description: 'Пациент: Иван Иванов, время: 14:00'
                },
                {
                    title: 'Собрание команды',
                    start: '2024-12-10',
                    description: 'Обсуждение планов на следующий месяц'
                },
                {
                    title: 'Контроль запасов',
                    start: '2024-12-12',
                    description: 'Инвентаризация материалов'
                }
            ],
            eventClick: function (info) {
                alert(`Событие: ${info.event.title}\nОписание: ${info.event.extendedProps.description}`);
            }
        });

        calendar.render();
    } else {
        console.error('Элемент с ID "calendar" не найден.');
    }
});

