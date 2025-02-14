
document.getElementById("login-form").addEventListener("submit", async function (e) {
  e.preventDefault();

  const login = document.getElementById("login").value;
  const password = document.getElementById("password").value;

  const check = await sendLoginRequest(login, password);

  if (check) {
    alert("Login successful!");

    
    console.log("Clinic Info сохранён:", localStorage.getItem("clinicInfo"));
    console.log("Clinic ID сохранён:", localStorage.getItem("clinic_id"));
    console.log("Doctor ID сохранён:", localStorage.getItem("doctor_id"));

    window.location.href = "index.html";
  } else {
    alert("Invalid email or password. Please try again.");
  }
});



// Функция для отправки запроса с логином и паролем
async function sendLoginRequest(login, password) {
  const url = 'http://localhost:9091/login';  // URL сервера для входа

  const data = {
    login: login,
    password: password
  };

  try {
    const response = await fetch(url, {
      method: 'POST',
      headers: {
        'Content-Type': 'application/json',
      },
      body: JSON.stringify(data),
    });

    if (response.ok) {
      const responseData = await response.json();
      console.log('Вход успешен:', responseData);
      

      localStorage.setItem("clinicInfo", JSON.stringify(responseData.clinicInfo));
      localStorage.setItem("clinic_id", responseData.clinic_id);
      localStorage.setItem("doctor_id", responseData.doctor_id);
      localStorage.setItem("role", responseData.role);
      localStorage.setItem("userId", responseData.userId);

      
      
      
      return true; // Возвращаем true, если вход успешен
    } else {
      console.log('Ошибка входа');
      return false; // Возвращаем false, если вход неуспешен
    }
    
  } catch (error) {
    console.error('Ошибка запроса:', error);
    return false;  // Возвращаем false, если ошибка запроса
  }
}

// // Функция для выполнения выхода
// function logout() {
//   localStorage.clear();
//   window.location.href = '/logout';  // Перенаправление на страницу выхода
// }
