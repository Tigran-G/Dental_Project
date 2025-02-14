document.getElementById('createAccountForm').addEventListener('submit', async function (event) {
    event.preventDefault();

    const name = document.getElementById('name').value;
    const address = document.getElementById('address').value;
    const phone = document.getElementById('phone').value;
    const email = document.getElementById('email').value;
    const login = document.getElementById('login').value;
    const password = document.getElementById('password').value;
    const confirmPassword = document.getElementById('confirmPassword').value;
    const role = "admin";
    
    const messageElement = document.getElementById('message');
    if (password !== confirmPassword) {
        messageElement.textContent = "Passwords do not match!";
        messageElement.style.color = "#d9534f";
        return;
    }
 
    const userData = {name, address, phone, email, login, password, role };

    try {
        const response = await fetch('http://localhost:9091/create_an_account', {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json',
            },
            body: JSON.stringify(userData),
        });

        if (response.ok) {
            const result = await response.json();
            messageElement.textContent = result.message || "Account created successfully!";
            messageElement.style.color = "#28a745";
        } else {
            const errorData = await response.json();
            messageElement.textContent = errorData.message || "Failed to create account. Please try again.";
            messageElement.style.color = "#d9534f";
        }
    } catch (error) {
        console.error('Error:', error);
        messageElement.textContent = "An error occurred. Please try again later.";
        messageElement.style.color = "#d9534f";
    }
});