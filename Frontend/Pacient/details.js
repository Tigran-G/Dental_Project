document.getElementById("Pacient-create").addEventListener("submit", async function (e) {
    e.preventDefault();
  
    const FirstName = document.getElementById("FirstName").value;
    const LastName = document.getElementById("LastName").value;
    const MiddleName = document.getElementById("MiddleName").value;
    const DateOfBirth = document.getElementById("DateOfBirth").value;
    const Address = document.getElementById("Address").value;
    const Phone = document.getElementById("Phone").value;
    const Email = document.getElementById("Email").value;
    const Occupation = document.getElementById("Occupation").value;
    const ConsentToDataProcessing = document.getElementById("ConsentToDataProcessing").checked;
    const ConsentToSMS = document.getElementById("ConsentToSMS").checked;
    const FillDate = document.getElementById("FillDate").value;

    const userData = { FirstName, LastName, MiddleName, DateOfBirth, Address, Phone, 
                       Email, Occupation, ConsentToDataProcessing, ConsentToSMS, FillDate };

    try {
        const response = await fetch('http://localhost:9091/add_patients', {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json',
            },
            body: JSON.stringify(userData),
        });

        const messageElement = document.getElementById("message");

        if (response.ok) {
            const result = await response.json();
            messageElement.textContent = result.message || "Пациент успешно добавлен!";
            messageElement.style.color = "#28a745";
            window.location.href = "patients.html";
        } else {
            const errorData = await response.json();
            messageElement.textContent = errorData.message || "Ошибка при добавлении пациента.";
            messageElement.style.color = "#d9534f";
        }
    } catch (error) {
        console.error('Ошибка:', error);
        document.getElementById("message").textContent = "Произошла ошибка, попробуйте позже.";
        document.getElementById("message").style.color = "#d9534f";
    }
});