const API_URL = "http://localhost:9091"; // Адрес бэкенда

// Получение данных из localStorage
const clinic_id = Number(localStorage.getItem("clinic_id"));
const doctor_id = Number(localStorage.getItem("doctor_id"));
const role = localStorage.getItem("role");
const user_id = Number(localStorage.getItem("userId"));

console.log(clinic_id, doctor_id, role, user_id);

// Функция обновления списка докторов для админа
function updateDoctorSelect() {
    const doctorSelect = document.getElementById("doctor_id");
    doctorSelect.innerHTML = "";
    doctorsList.forEach(doctor => {
        const option = document.createElement("option");
        option.value = doctor.id;
        option.textContent = `${doctor.first_name} ${doctor.last_name}`;
        doctorSelect.appendChild(option);
    });
}

// Добавление товара
document.getElementById("addForm").addEventListener("submit", async (event) => {
    event.preventDefault();

    const item = {
        clinic_id,
        name: document.getElementById("name").value,
        quantity: parseInt(document.getElementById("quantity").value),
        status: document.getElementById("status").value,
        user_id
    };

    const response = await fetch(`${API_URL}/AddItem_Inventory`, {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify(item)
    });

    const data = await response.json();
    alert(data.message);
    getAllItems();
});

function getStockStatus(quantity) {
    if (quantity <= 0) return "Отсутствует";
    if (quantity < 5) return "Заканчивается";
    return "В наличии";
}

// Получение всех товаров
async function getAllItems() {
    const response = await fetch(`${API_URL}/GetAllItems_Inventory`, {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ clinic_id })
    });

    const data = await response.json();
    const list = document.getElementById("inventoryList");
    list.innerHTML = "";

    data.items.forEach((item) => {
        const li = document.createElement("li");
        
        // Определяем статус по количеству
        const status = getStockStatus(item.quantity);

        li.textContent = `${item.name} (x${item.quantity}) - ${status}`;

        const increaseButton = document.createElement("button");
        increaseButton.textContent = "+";
        increaseButton.onclick = () => updateStock(item.id, "increase");

        const decreaseButton = document.createElement("button");
        decreaseButton.textContent = "-";
        decreaseButton.onclick = () => updateStock(item.id, "decrease");

        const deleteButton = document.createElement("button");
        deleteButton.textContent = "Удалить";
        deleteButton.onclick = () => deleteItem(item.id);

        li.appendChild(increaseButton);
        li.appendChild(decreaseButton);
        li.appendChild(deleteButton);
        list.appendChild(li);
    });
}


// Получение товара по ID
async function searchItemById() {
    const itemId = Number(document.getElementById("searchId").value);
    if (!itemId) return;

    const response = await fetch(`${API_URL}/GetItemById_Inventory`, {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ clinic_id, id: itemId })
    });
    const data = await response.json();

    if (data.item) {
        document.getElementById("searchResult").textContent = `Товар: ${data.item.name}, Количество: ${data.item.quantity}`;
    } else {
        document.getElementById("searchResult").textContent = "Товар не найден";
    }
}

// Получение товаров с низким запасом
async function getLowStockItems() {
    let threshold = 5;
    const response = await fetch(`${API_URL}/GetLowStockItems_Inventory`, {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ clinic_id, threshold })
    });
    const data = await response.json();

    const list = document.getElementById("lowStockList");
    list.innerHTML = "";

    data.low_stock_items.forEach((item) => {
        const li = document.createElement("li");
        // Теперь вызываем getStockStatus(item.quantity)
        li.textContent = `${item.name} (x${item.quantity}) - ${getStockStatus(item.quantity)}`;
        list.appendChild(li);
    });
}


// Обновление количества товара
async function updateStock(id, action) {
    const endpoint = action === "increase" ? "/IncreaseStock_Inventory" : "/DecreaseStock_Inventory";
    const quantity = 1; // Изменение количества (по умолчанию на 1)

    const response = await fetch(`${API_URL}${endpoint}`, {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ clinic_id, id, user_id , quantity })
    });

    const data = await response.json();
    alert(data.message);
    getAllItems();
}

// Удаление товара
async function deleteItem(id) {
    if (!confirm("Вы уверены, что хотите удалить этот товар?")) return;

    const response = await fetch(`${API_URL}/DeleteItem_Inventory`, {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ clinic_id, id, user_id })
    });

    const data = await response.json();
    alert(data.message);
    getAllItems();
}

// Получение истории склада
async function getHistory() {
    const response = await fetch(`${API_URL}/GetHistory_Inventory`, {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ clinic_id })
    });

    const data = await response.json();

    const list = document.getElementById("historyList");
    list.innerHTML = "";

    data.history.forEach((entry) => {
        const li = document.createElement("li");
        li.textContent = `${entry.action} - ID товара: ${entry.item_id} (${entry.quantity})`;
        list.appendChild(li);
    });
}

// Загрузка данных при открытии страницы
document.addEventListener("DOMContentLoaded", () => {
    getAllItems();
    getLowStockItems();
    getHistory();
});
