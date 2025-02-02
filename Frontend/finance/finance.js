// Данные для примера
const transactions = [
    {
        date: "2024-01-01",
        patient: "Иван Иванов",
        procedure: "Чистка зубов",
        cost: 5000,
        status: "Оплачено",
        paymentMethod: "Наличные",
    },
    {
        date: "2024-01-02",
        patient: "Анна Петрова",
        procedure: "Лечение кариеса",
        cost: 3000,
        status: "Не оплачено",
        paymentMethod: "",
    },
    {
        date: "2024-01-03",
        patient: "Олег Смирнов",
        procedure: "Имплантация",
        cost: 15000,
        status: "Оплачено",
        paymentMethod: "Карта",
    },
];

// Функция для загрузки транзакций
function loadTransactions() {
    const table = document.getElementById("transaction-table");
    let totalRevenue = 0;
    let totalExpenses = 5000; // Пример расходов
    let pendingPayments = 0;

    transactions.forEach((t) => {
        const row = document.createElement("tr");
        row.innerHTML = `
            <td>${t.date}</td>
            <td>${t.patient}</td>
            <td>${t.procedure}</td>
            <td>${t.cost} руб.</td>
            <td>${t.status}</td>
            <td>${t.paymentMethod}</td>
        `;
        table.appendChild(row);

        if (t.status === "Оплачено") {
            totalRevenue += t.cost;
        } else {
            pendingPayments += t.cost;
        }
    });

    // Обновление статистики
    document.getElementById("total-revenue").textContent = `${totalRevenue} руб.`;
    document.getElementById("pending-payments").textContent = `${pendingPayments} руб.`;
    document.getElementById("total-expenses").textContent = `${totalExpenses} руб.`;
    document.getElementById("net-profit").textContent = `${totalRevenue - totalExpenses} руб.`;
}

// Загрузка данных при старте
document.addEventListener("DOMContentLoaded", loadTransactions);
