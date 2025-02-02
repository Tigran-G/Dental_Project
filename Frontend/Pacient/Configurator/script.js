// Данные о зубах
const teeth = [
  
  { number: 28, status: "healthy", notes: "" },
  { number: 27, status: "crown", notes: "" },
  { number: 26, status: "implant", notes: "" },
  { number: 25, status: "missing", notes: "" },
  { number: 24, status: "healthy", notes: "" },
  { number: 23, status: "healthy", notes: "" },
  { number: 22, status: "healthy", notes: "" },
  { number: 21, status: "healthy", notes: "" },
  { number: 11, status: "healthy", notes: "" },
  { number: 12, status: "crown", notes: "" },
  { number: 13, status: "implant", notes: "" },
  { number: 14, status: "missing", notes: "" },
  { number: 15, status: "healthy", notes: "" },
  { number: 16, status: "healthy", notes: "" },
  { number: 17, status: "healthy", notes: "" },
  { number: 18, status: "healthy", notes: "" },
  // Нижняя челюсть (31–48)
  
  { number: 48, status: "healthy", notes: "" },
  { number: 47, status: "crown", notes: "" },
  { number: 46, status: "implant", notes: "" },
  { number: 45, status: "missing", notes: "" },
  { number: 44, status: "healthy", notes: "" },
  { number: 43, status: "healthy", notes: "" },
  { number: 42, status: "healthy", notes: "" },
  { number: 41, status: "healthy", notes: "" },
  { number: 31, status: "healthy", notes: "" },
  { number: 32, status: "crown", notes: "" },
  { number: 33, status: "implant", notes: "" },
  { number: 34, status: "missing", notes: "" },
  { number: 35, status: "healthy", notes: "" },
  { number: 36, status: "healthy", notes: "" },
  { number: 37, status: "healthy", notes: "" },
  { number: 38, status: "healthy", notes: "" },
];

// Элементы DOM
const upperJaw = document.getElementById("upper-jaw");
const lowerJaw = document.getElementById("lower-jaw");
const editor = document.getElementById("tooth-editor");
const toothNumberEl = document.getElementById("tooth-number");
const toothStatusEl = document.getElementById("tooth-status");
const toothNotesEl = document.getElementById("tooth-notes");

let selectedTooth = null;

// Рендеринг зубов
function renderTeeth() {
  upperJaw.innerHTML = ""; // Очищаем верхнюю челюсть
  lowerJaw.innerHTML = ""; // Очищаем нижнюю челюсть

  teeth.forEach(function (tooth) {
    const toothDiv = document.createElement("div");
    toothDiv.className = "tooth";

    const toothImg = document.createElement("img");
    toothImg.src = getToothImagePath(tooth.number, tooth.status); // Путь к изображению
    toothImg.alt = `Tooth ${tooth.number}`;
    toothImg.style.width = "100%";
    toothImg.style.height = "auto";

    toothDiv.onclick = function () {
      openEditor(tooth);
    };

    toothDiv.appendChild(toothImg);

    if (tooth.number >= 11 && tooth.number <= 28) {
      upperJaw.appendChild(toothDiv); // Верхняя челюсть
    } else if (tooth.number >= 31 && tooth.number <= 48) {
      lowerJaw.appendChild(toothDiv); // Нижняя челюсть
    }
  });
}

// Открыть редактор зуба
function openEditor(tooth) {
  selectedTooth = tooth;
  toothNumberEl.textContent = tooth.number;
  toothStatusEl.value = tooth.status;
  toothNotesEl.value = tooth.notes;
  editor.style.display = "block"; // Показать окно редактора
}

// Закрыть редактор зуба
function closeEditor() {
  selectedTooth = null;
  editor.style.display = "none"; // Скрыть окно редактора
}

// Функция для получения пути изображения в зависимости от статуса зуба
function getToothImagePath(number, status) {
  switch (status) {
    case "healthy":
      return `images/teeth/${number}.png`; // Стандартное изображение
    case "implant":
      return `images/teeth/implant/implant_${number}.png`; // Для имплантов
    case "missing":
      return `images/teeth/delete/delete_${number}.png`; // Для отсутствующих зубов
    default:
      return `images/teeth/${number}.png`; // По умолчанию
  }
}

// Обновить изображение зуба
function updateToothImage(tooth) {
  const toothImg = document.querySelector(`.tooth img[alt="Tooth ${tooth.number}"]`);
  if (toothImg) {
    toothImg.src = getToothImagePath(tooth.number, tooth.status); // Обновляем путь
  }
}

// Сохранить изменения зуба
function saveTooth() {
  if (!selectedTooth) return;

  selectedTooth.status = toothStatusEl.value;
  selectedTooth.notes = toothNotesEl.value;
  updateToothImage(selectedTooth); // Обновляем изображение только для измененного зуба
  closeEditor();
  renderTeeth(); // harcakana
}

// Инициализация
renderTeeth();