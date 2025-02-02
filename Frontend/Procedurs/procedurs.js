// Переключение вкладок
const tabs = document.querySelectorAll('.tab');
const tabContents = document.querySelectorAll('.tab-content');


// Wait for the DOM to fully load
document.addEventListener('DOMContentLoaded', function () {
    const tabs = document.querySelectorAll('.tab');
    const contents = document.querySelectorAll('.tab-content');

    // Add click event listeners to each tab
    tabs.forEach(tab => {
        tab.addEventListener('click', function () {
            // Remove 'active' class from all tabs and content
            tabs.forEach(t => t.classList.remove('active'));
            contents.forEach(c => c.classList.remove('active'));

            // Add 'active' class to the clicked tab
            tab.classList.add('active');

            // Find the corresponding content by tab's data-tab attribute
            const tabContent = document.getElementById('tab-' + tab.getAttribute('data-tab'));
            tabContent.classList.add('active');
        });
    });
});
document.querySelectorAll('.add-procedure-btn').forEach(button => {
    button.addEventListener('click', () => {
      const procedureName = button.parentElement.querySelector('h2').textContent;
      const patientName = prompt("Введите имя пациента:");
  
      if (patientName) {
        alert(`Процедура "${procedureName}" добавлена к пациенту "${patientName}".`);
        // Logic to save the procedure for the patient in the backend
      }
    });
  });
  
