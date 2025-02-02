// const clinicId = localStorage.getItem("clinic_id");

// let documents = [];



// // Функция для обновления таблицы документов
// function updateDocumentsTable() {
//     const table = document.getElementById("documents-table");
//     table.innerHTML = "";

//     documents.forEach((doc, index) => {
//         const row = document.createElement("tr");

//         row.innerHTML = `
//             <td>${doc.name}</td>
//             <td>${doc.type}</td>
//             <td>${doc.date}</td>
//             <td>
//                 <button onclick="removeDocument(${index})">Удалить</button>
//             </td>
//         `;
//         row.addEventListener("dblclick", () => {
//             if (doc.url) {
//                 window.open(doc.url, "_blank"); // Открываем URL документа в новой вкладке
//             } else {
//                 alert("URL документа не задан.");
//             }
//         });        
//         table.appendChild(row);
//     });


//     document.getElementById("total-documents").textContent = documents.length;
// }

// // Удаление документа
// function removeDocument(index) {
//     documents.splice(index, 1);
//     updateDocumentsTable();
// }

// // Открытие формы добавления
// document.getElementById("add-document-button").addEventListener("click", () => {
//     document.getElementById("add-document-form").classList.remove("hidden");
// });

// // Закрытие формы
// document.getElementById("cancel-add-document").addEventListener("click", () => {
//     document.getElementById("add-document-form").classList.add("hidden");
// });

// document.getElementById("save-document").addEventListener("click", async () => {
    
    
//     const name = document.getElementById("document-name").value;
//     const type = document.getElementById("document-type").value;
//     //const uploadedBy = 1; // Идентификатор пользователя
//     const fileInput = document.getElementById("document-file");

//     if (!fileInput.files.length) {
//         alert("Пожалуйста, выберите файл.");
//         return;
//     }

//     // Создаем FormData для отправки файлов
//     const formData = new FormData();
//     formData.append("name", name);
//     formData.append("type", type);
//     formData.append("clinic_id", clinicId);
//     //formData.append("uploaded_by", uploadedBy);
//     formData.append("file_data", fileInput.files[0]); // Добавляем файл

    
//     try {
//         const response = await fetch("http://localhost:9091/upload-document", {
//             method: "POST",
//             body: formData,
//         });
//         console.log(response);
//         if (response.ok) {
//             alert("Документ успешно загружен!");
//         } else {
//             const errorResponse = await response.json();
//             console.error("Ошибка загрузки:", errorResponse);
//             alert("Ошибка загрузки документа.");
//         }
//     } catch (error) {
//         console.error("Ошибка запроса:", error);
//         alert("Ошибка связи с сервером.");
//     }
// });


// // Загрузка всех документов с сервера
// async function fetchDocuments() {
//     try {
//         const requestBody = {
//             clinic_id: clinicId // Обязательно проверьте, что clinicId определен и содержит корректное значение
//         };

//         const response = await fetch("http://localhost:9091/get-documents", {
//             method: "POST",
//             headers: {
//                 "Content-Type": "application/json", // Указываем, что данные в формате JSON
//             },
//             body: JSON.stringify(requestBody), // Сериализуем объект в JSON
//         });

//         if (response.ok) {
//             const data = await response.json();
//             console.log("Полученные данные:", data);

//             if (data.status === "success") {
//                 // Извлекаем массив документов из ответа
//                 documents = data.documents;
//                 updateDocumentsTable(); // Обновляем таблицу
//             } else {
//                 console.error("Ошибка ответа сервера:", data.message);
//             }
//         } else {
//             console.error("Ошибка загрузки документов:", response.status);
//         }
//     } catch (error) {
//         console.error("Ошибка запроса:", error);
//     }
// }


// // Инициализация
// document.addEventListener("DOMContentLoaded", () => {
//     fetchDocuments(); // Загружаем документы при инициализации
//     updateDocumentsTable();
// });
const clinicId = localStorage.getItem("clinic_id");

let documents = [];

function getMimeTypeFromHeader(byteArray) {
    // Считываем первые 4 байта файла
    const header = Array.from(byteArray.slice(0, 4)).map(b => b.toString(16).padStart(2, '0')).join(' ').toUpperCase();

    switch (header) {
        case "89 50 4E 47": // PNG
            return "image/png";
        case "FF D8 FF DB": // JPEG
        case "FF D8 FF E0":
        case "FF D8 FF E1":
        case "FF D8 FF EE":
            return "image/jpeg";
        case "25 50 44 46": // PDF
            return "application/pdf";
        case "50 4B 03 04": // ZIP
            return "application/zip";
        default:
            return "application/octet-stream"; // Неизвестный тип
    }
}

// Функция для обновления таблицы документов
function updateDocumentsTable() {
    const table = document.getElementById("documents-table");
    table.innerHTML = "";

    documents.forEach((doc, index) => {
        const row = document.createElement("tr");

        row.innerHTML = `
            <td>${doc.name}</td>
            <td>${doc.type}</td>
            <td>${doc.uploaded_at}</td>
            <td>
                <button onclick="removeDocument(${index})">Удалить</button>
            </td>
        `;

        // Открытие документа в новой вкладке
        row.addEventListener("dblclick", () => {
            openDocumentInNewTab(index);
        });

        table.appendChild(row);
    });

    document.getElementById("total-documents").textContent = documents.length;
}

// Удаление документа
function removeDocument(index) {
    documents.splice(index, 1);
    updateDocumentsTable();
}

// Открытие документа в новой вкладке
function openDocumentInNewTab(index) {
    const doc = documents[index];
    const fileDataBase64 = doc.file_data;

    console.log("MIME-тип файла:", doc.type || "не указан");

    if (fileDataBase64) {
        const byteCharacters = atob(fileDataBase64);
        const byteArrays = [];
        for (let offset = 0; offset < byteCharacters.length; offset += 512) {
            const slice = byteCharacters.slice(offset, offset + 512);
            const byteNumbers = new Array(slice.length);
            for (let i = 0; i < slice.length; i++) {
                byteNumbers[i] = slice.charCodeAt(i);
            }
            byteArrays.push(new Uint8Array(byteNumbers));
        }

        const byteArray = new Uint8Array(atob(fileDataBase64).split("").map(c => c.charCodeAt(0)));
        const mimeType = getMimeTypeFromHeader(byteArray);
        
        console.log("Определенный MIME-тип:", mimeType);
        
        // Создаем Blob с правильным MIME-типом
        const blob = new Blob([byteArray], { type: mimeType });
        const blobUrl = URL.createObjectURL(blob);
        window.open(blobUrl, "_blank");
    } else {
        alert("Ошибка: файл не найден.");
    }
}


// Открытие формы добавления
document.getElementById("add-document-button").addEventListener("click", () => {
    document.getElementById("add-document-form").classList.remove("hidden");
});

// Закрытие формы
document.getElementById("cancel-add-document").addEventListener("click", () => {
    document.getElementById("add-document-form").classList.add("hidden");
});

document.getElementById("save-document").addEventListener("click", async () => {
    const name = document.getElementById("document-name").value;
    const type = document.getElementById("document-type").value;
    const fileInput = document.getElementById("document-file");

    if (!fileInput.files.length) {
        alert("Пожалуйста, выберите файл.");
        return;
    }

    const formData = new FormData();
    formData.append("name", name);
    formData.append("type", type);
    formData.append("clinic_id", clinicId);
    formData.append("file_data", fileInput.files[0]);

    try {
        const response = await fetch("http://localhost:9091/upload-document", {
            method: "POST",
            body: formData,
        });

        if (response.ok) {
            alert("Документ успешно загружен!");
        } else {
            const errorResponse = await response.json();
            console.error("Ошибка загрузки:", errorResponse);
            alert("Ошибка загрузки документа.");
        }
    } catch (error) {
        console.error("Ошибка запроса:", error);
        alert("Ошибка связи с сервером.");
    }
});

// Загрузка всех документов с сервера
async function fetchDocuments() {
    try {
        const requestBody = {
            clinic_id: clinicId
        };

        const response = await fetch("http://localhost:9091/get-documents", {
            method: "POST",
            headers: {
                "Content-Type": "application/json",
            },
            body: JSON.stringify(requestBody),
        });
        
        if (response.ok) {
            const data = await response.json();

            if (data.status === "success") {
                documents = data.documents;
                updateDocumentsTable();
            } else {
                console.error("Ошибка ответа сервера:", data.message);
            }
        } else {
            console.error("Ошибка загрузки документов:", response.status);
        }
    } catch (error) {
        console.error("Ошибка запроса:", error);
    }
}

// Инициализация
document.addEventListener("DOMContentLoaded", () => {
    fetchDocuments();
    updateDocumentsTable();
});
