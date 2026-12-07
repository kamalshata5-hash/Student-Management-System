const form = document.getElementById("studentForm");
const studentsBody = document.getElementById("studentsBody");
const totalStudents = document.getElementById("totalStudents");
const visibleCount = document.getElementById("visibleCount");
const searchInput = document.getElementById("searchInput");
const toast = document.getElementById("toast");
let students = [];

function notify(message, isError = false) {
  toast.textContent = message;
  toast.className = "toast show" + (isError ? " error" : "");
  window.clearTimeout(notify.timer);
  notify.timer = window.setTimeout(() => toast.className = "toast", 2800);
}

async function api(url, options = {}) {
  const response = await fetch(url, {
    headers: { "Content-Type": "application/json" },
    ...options
  });
  const data = response.status === 204 ? {} : await response.json();
  if (!response.ok) throw new Error(data.error || "Something went wrong.");
  return data;
}

function renderStudents() {
  const query = searchInput.value.trim().toLowerCase();
  const filtered = students.filter(student =>
    String(student.id).includes(query) || student.name.toLowerCase().includes(query)
  );

  totalStudents.textContent = students.length;
  visibleCount.textContent = `${filtered.length} record${filtered.length === 1 ? "" : "s"}`;

  if (!filtered.length) {
    studentsBody.innerHTML = `<tr><td colspan="4" class="empty-state">${
      students.length ? "No matching students." : "No students yet. Add your first record."
    }</td></tr>`;
    return;
  }

  studentsBody.innerHTML = filtered.map(student => `
    <tr>
      <td><span class="id-badge">#${student.id}</span></td>
      <td>${escapeHtml(student.name)}</td>
      <td>${student.age}</td>
      <td><button class="delete-button" data-id="${student.id}" type="button">Delete</button></td>
    </tr>
  `).join("");
}

function escapeHtml(value) {
  return String(value).replace(/[&<>"']/g, char => ({
    "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;"
  })[char]);
}

async function loadStudents() {
  try {
    students = await api("/api/students");
    renderStudents();
    document.getElementById("tableMessage").textContent = "Connected to local SQLite database";
  } catch (error) {
    notify(error.message, true);
    document.getElementById("tableMessage").textContent = "Could not load records";
  }
}

form.addEventListener("submit", async event => {
  event.preventDefault();
  const student = {
    id: Number(document.getElementById("studentId").value),
    name: document.getElementById("studentName").value.trim(),
    age: Number(document.getElementById("studentAge").value)
  };

  try {
    await api("/api/students", {
      method: "POST",
      body: JSON.stringify(student)
    });
    form.reset();
    await loadStudents();
    notify("Student added successfully!");
  } catch (error) {
    notify(error.message, true);
  }
});

studentsBody.addEventListener("click", async event => {
  const button = event.target.closest(".delete-button");
  if (!button) return;
  const id = Number(button.dataset.id);
  if (!window.confirm(`Delete student #${id}?`)) return;

  try {
    await api(`/api/students/${id}`, { method: "DELETE" });
    await loadStudents();
    notify("Student deleted successfully.");
  } catch (error) {
    notify(error.message, true);
  }
});

searchInput.addEventListener("input", renderStudents);
document.getElementById("refreshButton").addEventListener("click", loadStudents);
loadStudents();
