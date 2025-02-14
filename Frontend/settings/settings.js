const clinic_id = Number(localStorage.getItem("clinic_id"));
console.log("Clinic_Id ", clinic_id);

// Сохранение личных настроек
document.getElementById("save-user-settings").addEventListener("click", () => {
    const username = document.getElementById("username").value;
    const password = document.getElementById("password").value;

    if (username && password) {
        alert(`Личные настройки сохранены:\nИмя пользователя: ${username}`);
    } else {
        alert("Заполните все поля.");
    }
});

// Сохранение настроек клиники
document.getElementById("save-clinic-settings").addEventListener("click", () => {
    const clinicName = document.getElementById("clinic-name").value;
    const clinicAddress = document.getElementById("clinic-address").value;

    if (clinicName && clinicAddress) {
        alert(`Настройки клиники сохранены:\nНазвание: ${clinicName}\nАдрес: ${clinicAddress}`);
    } else {
        alert("Заполните все поля.");
    }
});



document.addEventListener("DOMContentLoaded", () => {
    const userRoleSelect = document.getElementById("user-role");
    const specializationContainer = document.getElementById("specialization-container");

    // Слушаем изменения в выборе роли
    userRoleSelect.addEventListener("change", () => {
        if (userRoleSelect.value === "doctor") {
            // Если выбрана роль "Doctor", добавляем поле для специализации
            if (!document.getElementById("specialization")) {
                const label = document.createElement("label");
                label.setAttribute("for", "specialization");
                label.textContent = "Специализация врача:";

                const input = document.createElement("input");
                input.type = "text";
                input.id = "specialization";
                input.placeholder = "Введите специализацию";

                specializationContainer.appendChild(label);
                specializationContainer.appendChild(input);
            }
        } else {
            // Если выбрана любая другая роль, удаляем поле для специализации
            specializationContainer.innerHTML = "";
        }
    });

    // Обработчик для кнопки "Сохранить"
    document.getElementById("add-user-button").addEventListener("click", async () => {
        const firstName = document.getElementById("first-name").value.trim();
        const lastName = document.getElementById("last-name").value.trim();
        const middleName = document.getElementById("middle-name").value.trim();
        const specialization = document.getElementById("specialization").value.trim();
        const working = document.getElementById("working").value === "true";
        const address = document.getElementById("address").value.trim();
        const phone = document.getElementById("phone").value.trim();
        const email = document.getElementById("email").value.trim();
        const userRole = document.getElementById("user-role").value.trim();
        const login = document.getElementById("login").value.trim();
        const passw = document.getElementById("passw").value.trim();
        
        if (!firstName || !lastName || !login || !passw) {
            alert("Пожалуйста, заполните все обязательные поля!");
            return;
        }
    
        const requestBody = {
            first_name: firstName,
            last_name: lastName,
            middle_name: middleName,
            specialization,
            working,
            address,
            phone,
            email,
            userRole,
            login,
            passw,
            clinic_id,
        };
    
        console.log("Отправка данных:", requestBody);
    
        try {
            const response = await fetch("http://localhost:9091/add-user", {
                method: "POST",
                headers: { "Content-Type": "application/json" },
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
    });
    
});



// Сохранение системных настроек
document.getElementById("save-system-settings").addEventListener("click", () => {
    const theme = document.getElementById("theme").value;
    const language = document.getElementById("language").value;

    alert(`Системные настройки сохранены:\nТема: ${theme}\nЯзык: ${language}`);
});
