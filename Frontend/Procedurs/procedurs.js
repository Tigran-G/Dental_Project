// // Переключение вкладок
// const tabs = document.querySelectorAll('.tab');
// const tabContents = document.querySelectorAll('.tab-content');


// // Wait for the DOM to fully load
// document.addEventListener('DOMContentLoaded', function () {
//     const tabs = document.querySelectorAll('.tab');
//     const contents = document.querySelectorAll('.tab-content');

//     // Add click event listeners to each tab
//     tabs.forEach(tab => {
//         tab.addEventListener('click', function () {
//             // Remove 'active' class from all tabs and content
//             tabs.forEach(t => t.classList.remove('active'));
//             contents.forEach(c => c.classList.remove('active'));

//             // Add 'active' class to the clicked tab
//             tab.classList.add('active');

//             // Find the corresponding content by tab's data-tab attribute
//             const tabContent = document.getElementById('tab-' + tab.getAttribute('data-tab'));
//             tabContent.classList.add('active');
//         });
//     });
// });
// document.querySelectorAll('.add-procedure-btn').forEach(button => {
//     button.addEventListener('click', () => {
//       const procedureName = button.parentElement.querySelector('h2').textContent;
//       const patientName = prompt("Введите имя пациента:");
  
//       if (patientName) {
//         alert(`Процедура "${procedureName}" добавлена к пациенту "${patientName}".`);
//         // Logic to save the procedure for the patient in the backend
//       }
//     });
//   });







// document.addEventListener('DOMContentLoaded', function () {
//   // Переключение вкладок
//   const tabs = document.querySelectorAll('.tab');
//   const tabContents = document.querySelectorAll('.tab-content');

//   tabs.forEach(tab => {
//       tab.addEventListener('click', function () {
//           tabs.forEach(t => t.classList.remove('active'));
//           tabContents.forEach(c => c.classList.remove('active'));

//           tab.classList.add('active');
//           const tabContent = document.getElementById('tab-' + tab.getAttribute('data-tab'));
//           tabContent.classList.add('active');
//       });
//   });

// Функция для запроса номера зуба
// Функция для запроса номера зуба
// Функция для запроса номера зуба
document.addEventListener('DOMContentLoaded', function () {
  async function fetchProcedures() {
      try {
          const response = await fetch('http://localhost:9091/get_procedures_type', {
              method: 'POST',
              headers: { 'Content-Type': 'application/json' },
              body: JSON.stringify({})
          });

          const procedures = await response.json();
          const categories = [...new Set(procedures.map(p => p.category))];

          categories.forEach((category, index) => {
              const categoryTab = document.createElement('div');
              categoryTab.classList.add('tab');
              categoryTab.textContent = category;
              categoryTab.setAttribute('data-tab', 'tab-' + (index + 1));

              const tabContent = document.createElement('div');
              tabContent.classList.add('tab-content');
              tabContent.id = 'tab-' + (index + 1);

              const categoryProcedures = procedures.filter(p => p.category === category);
              const procedureList = document.createElement('div');
              procedureList.classList.add('procedures');

              categoryProcedures.forEach(procedure => {
                  const procedureCard = document.createElement('div');
                  procedureCard.classList.add('procedure-card');
                  procedureCard.innerHTML = `
                      <h2>${procedure.name}</h2>
                      <p>${procedure.description}</p>
                      <button class="add-procedure-btn">Добавить к пациенту</button>
                  `;

                  procedureCard.querySelector('.add-procedure-btn').addEventListener('click', function () {
                      //promptToothNumber(procedure, teeth);
                      promptToothNumber({
                        id: procedure.id,
                        name: procedure.name,
                        category: procedure.category.trim(),
                        description: procedure.description,
                        price: procedure.price,
                        duration: procedure.duration_minutes
                    }, teeth);
                  });
                  

                  procedureList.appendChild(procedureCard);
              });

              tabContent.appendChild(procedureList);
              document.querySelector('.tabs').appendChild(categoryTab);
              document.querySelector('#categories').appendChild(tabContent);
          });

          const tabs = document.querySelectorAll('.tab');
          const tabContents = document.querySelectorAll('.tab-content');

          tabs.forEach(tab => {
              tab.addEventListener('click', function () {
                  const targetTab = this.getAttribute('data-tab');

                  tabs.forEach(t => t.classList.remove('active'));
                  tabContents.forEach(content => content.classList.remove('active'));

                  this.classList.add('active');
                  document.getElementById(targetTab).classList.add('active');
              });
          });

          if (tabs.length > 0) {
              tabs[0].classList.add('active');
              tabContents[0].classList.add('active');
          }

      } catch (error) {
          console.error('Ошибка при получении процедур:', error);
      }
  }

  fetchProcedures();
});

function promptToothNumber(procedure, teeth) {
  const procedureData = {
    id: procedure.id,
    name: procedure.name,
    category: procedure.category,
    description: procedure.description,
    price: procedure.price,
    duration: procedure.duration,
  };
  console.log("Duration = " , procedureData.duration);
  const modal = document.createElement('div');
  modal.classList.add('modal');

  const modalContent = document.createElement('div');
  modalContent.classList.add('modal-content');

  const jawSelect = `
      <label for="jaw-selection">Выберите челюсть:</label>
      <select id="jaw-selection">
          <option value="">--Выберите--</option>
          <option value="upper">Верхняя</option>
          <option value="lower">Нижняя</option>
      </select>
  `;

  modalContent.innerHTML = `
      <h2>Выберите зубы для процедуры: ${procedureData.name}</h2>
      ${jawSelect}
      <div id="tooth-selection"></div>
      <button id="submit-tooth-number">Подтвердить</button>
      <button id="close-modal">Закрыть</button>
  `;

  modal.appendChild(modalContent);
  document.body.appendChild(modal);

  const jawSelection = modalContent.querySelector('#jaw-selection');
  const toothSelection = modalContent.querySelector('#tooth-selection');

  let selectedTeeth = new Set();

  function updateToothOptions() {
    const selectedJaw = jawSelection.value;
    toothSelection.innerHTML = '';

    if (!selectedJaw) return;

    const filteredTeeth = teeth.filter(tooth => {
      if (selectedJaw === 'upper') {
        return (tooth.number >= 11 && tooth.number <= 18) || (tooth.number >= 21 && tooth.number <= 28);
      } else {
        return (tooth.number >= 31 && tooth.number <= 38) || (tooth.number >= 41 && tooth.number <= 48);
      }
    });

    filteredTeeth.forEach(tooth => {
      const toothDiv = document.createElement('div');
      toothDiv.classList.add('tooth-option');
      toothDiv.textContent = `Зуб ${tooth.number} (${tooth.status})`;
      toothDiv.dataset.number = tooth.number;
      toothDiv.dataset.status = tooth.status;

      toothDiv.addEventListener('click', function () {
        const toothNum = parseInt(this.dataset.number, 10); // Приведение типа
        if (selectedTeeth.has(toothNum)) {
          selectedTeeth.delete(toothNum);
          this.style.backgroundColor = 'white';
          this.style.color = 'black';
        } else {
          selectedTeeth.add(toothNum);
          this.style.backgroundColor = '#87CEEB'; // Голубой цвет
          this.style.color = 'black';
        }
      });

      toothSelection.appendChild(toothDiv);
    });
  }

  jawSelection.addEventListener('change', updateToothOptions);

  modalContent.querySelector('#submit-tooth-number').addEventListener('click', function () {
    if (selectedTeeth.size === 0) {
      alert("Выберите хотя бы один зуб!");
      return;
    }

    const selectedTeethArray = [...selectedTeeth].map(number => ({
      number: number,
      status: teeth.find(t => t.number == number)?.status || "Неизвестно",
    }));

    let storedProcedures = JSON.parse(localStorage.getItem('selectedProcedures') || '[]');

    storedProcedures.push({
      procedure_id: procedureData.id,
      procedure_name: procedureData.name,
      category: procedureData.category,
      description: procedureData.description,
      price: procedureData.price,
      duration: procedureData.duration,
      tooth_numbers: selectedTeethArray.map(t => t.number),
    });

    localStorage.setItem('selectedProcedures', JSON.stringify(storedProcedures));

    alert(`Процедура "${procedureData.name}" (${procedureData.category}) добавлена для зубов: ${selectedTeethArray.map(t => `№${t.number}`).join(', ')}.\nЦена: ${procedureData.price} | Длительность: ${procedureData.duration} мин\nОписание: ${procedureData.description}`);

    document.body.removeChild(modal);
  });

  modalContent.querySelector('#close-modal').addEventListener('click', function () {
    document.body.removeChild(modal);
  });
}


// Пример массива зубов
const teeth = [
  { number: 28, status: "healthy" },
  { number: 27, status: "crown" },
  { number: 26, status: "implant" },
  { number: 25, status: "missing" },
  { number: 24, status: "healthy" },
  { number: 23, status: "healthy" },
  { number: 22, status: "healthy" },
  { number: 21, status: "healthy" },
  { number: 11, status: "healthy" },
  { number: 12, status: "crown" },
  { number: 13, status: "implant" },
  { number: 14, status: "missing" },
  { number: 15, status: "healthy" },
  { number: 16, status: "healthy" },
  { number: 17, status: "healthy" },
  { number: 18, status: "healthy" },
  { number: 48, status: "healthy" },
  { number: 47, status: "crown" },
  { number: 46, status: "implant" },
  { number: 45, status: "missing" },
  { number: 44, status: "healthy" },
  { number: 43, status: "healthy" },
  { number: 42, status: "healthy" },
  { number: 41, status: "healthy" }
];



document.addEventListener('DOMContentLoaded', function () {
  const addProcedureButton = document.getElementById('add-procedure-button');

  if (addProcedureButton) {
      addProcedureButton.addEventListener('click', function () {
          openProcedureForm();
      });
  }
});

function openProcedureForm() {
  const modal = document.createElement('div');
  modal.classList.add('modal');

  const modalContent = document.createElement('div');
  modalContent.classList.add('modal-content');

  modalContent.innerHTML = `
      <h2>Добавление процедуры</h2>
      <label>Название:</label>
      <input type="text" id="procedure-name" required>
      
      <label>Описание:</label>
      <textarea id="procedure-description" required></textarea>
      
      <label>Длительность (минуты):</label>
      <input type="number" id="procedure-duration" required>
      
      <label>Цена:</label>
      <input type="number" id="procedure-price" required>
      
      <label>Категория:</label>
      <input type="text" id="procedure-category" required>
      
      <button id="submit-procedure">Добавить</button>
      <button id="close-modal">Отмена</button>
  `;

  modal.appendChild(modalContent);
  document.body.appendChild(modal);

  modalContent.querySelector('#submit-procedure').addEventListener('click', async function () {
      const name = document.querySelector('#procedure-name').value;
      const description = document.querySelector('#procedure-description').value;
      const duration = document.querySelector('#procedure-duration').value;
      const price = document.querySelector('#procedure-price').value;
      const category = document.querySelector('#procedure-category').value;

      if (!name || !description || !duration || !price || !category) {
          alert("Заполните все поля!");
          return;
      }

      const requestData = {
          name,
          description,
          duration_minutes: duration,
          price,
          category,
          created_at: new Date().toISOString().replace('Z', '').slice(0, 23)
        };

      try {
          const response = await fetch('http://localhost:9091/add_procedure_type', {
              method: 'POST',
              headers: { 'Content-Type': 'application/json' },
              body: JSON.stringify(requestData)
          });

          if (response.ok) {
              alert("Процедура добавлена успешно!");
              document.body.removeChild(modal);
          } else {
              alert("Ошибка при добавлении процедуры!");
          }
      } catch (error) {
          console.error('Ошибка:', error);
      }
  });

  modalContent.querySelector('#close-modal').addEventListener('click', function () {
      document.body.removeChild(modal);
  });
}
