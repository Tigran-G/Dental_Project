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
            if (!document.getElementById("doctor-specialization")) {
                const label = document.createElement("label");
                label.setAttribute("for", "doctor-specialization");
                label.textContent = "Специализация врача:";

                const input = document.createElement("input");
                input.type = "text";
                input.id = "doctor-specialization";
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
        const userName = document.getElementById("user-name").value.trim();
        const userAddress = document.getElementById("user-address").value.trim();
        const userPhone = document.getElementById("user-phone").value.trim();
        const userRole = document.getElementById("user-role").value.trim();
        const login = document.getElementById("login").value.trim();
        const password = document.getElementById("password").value.trim();

        // Специализация врача, если выбрана роль "Doctor"
        let doctorSpecialization = "";
        if (userRole === "doctor") {
            const specializationInput = document.getElementById("doctor-specialization");
            if (specializationInput) {
                doctorSpecialization = specializationInput.value.trim();
            }
        }

            try {
                const requestBody = {
                    userName,
                    userAddress,
                    userPhone,
                    userRole,
                    doctorSpecialization,
                    login,
                    password,
                };

                console.log(requestBody);
                
                const response = await fetch("http://localhost:9091/add-user", {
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
       
    });
});



// Сохранение системных настроек
document.getElementById("save-system-settings").addEventListener("click", () => {
    const theme = document.getElementById("theme").value;
    const language = document.getElementById("language").value;

    alert(`Системные настройки сохранены:\nТема: ${theme}\nЯзык: ${language}`);
});
