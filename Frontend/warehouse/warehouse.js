// Данные склада
let warehouseItems = [
    { name: "Перчатки", quantity: 100, minimum: 20 },
    { name: "Маски", quantity: 50, minimum: 10 },
    { name: "Шприцы", quantity: 10, minimum: 5 },
];

// Обновление таблицы
function updateInventoryTable() {
    const table = document.getElementById("inventory-table");
    table.innerHTML = "";

    let lowStockItems = 0;

    warehouseItems.forEach((item, index) => {
        const row = document.createElement("tr");
        const status = item.quantity < item.minimum ? "Низкий остаток" : "Достаточно";

        if (status === "Низкий остаток") {
            lowStockItems++;
        }

        row.innerHTML = `
            <td>${item.name}</td>
            <td>${item.quantity}</td>
            <td>${item.minimum}</td>
            <td>${status}</td>
            <td>
                <button onclick="removeItem(${index})">Удалить</button>
            </td>
        `;
        table.appendChild(row);
    });

    document.getElementById("total-items").textContent = warehouseItems.length;
    document.getElementById("low-stock-items").textContent = lowStockItems;
}

// Удаление товара
function removeItem(index) {
    warehouseItems.splice(index, 1);
    updateInventoryTable();
}

// Открытие формы добавления
document.getElementById("add-item-button").addEventListener("click", () => {
    document.getElementById("add-item-form").classList.remove("hidden");
});

// Закрытие формы
document.getElementById("cancel-add-item").addEventListener("click", () => {
    document.getElementById("add-item-form").classList.add("hidden");
});

// Сохранение нового товара
document.getElementById("save-item").addEventListener("click", () => {
    const name = document.getElementById("item-name").value;
    const quantity = parseInt(document.getElementById("item-quantity").value, 10);
    const minimum = parseInt(document.getElementById("item-minimum").value, 10);

    if (name && quantity && minimum) {
        warehouseItems.push({ name, quantity, minimum });
        updateInventoryTable();
        document.getElementById("add-item-form").classList.add("hidden");
    }
});

// Инициализация
document.addEventListener("DOMContentLoaded", updateInventoryTable);
