// Formatting helper for readable HTML templates; values are escaped at their source.
function html(strings, ...values) {
  return strings.reduce(
    (result, part, index) => result + part + (values[index] ?? ""),
    "",
  );
}

// JavaScript handles navigation and input. C++ owns the records and calculations.
const pages = [
  ["home", "⌂", "Overview"],
  ["students", "◎", "Students"],
  ["attendance", "✓", "Mark attendance"],
  ["summary", "▤", "Attendance"],
  ["companion", "✦", "Leave companion"],
  ["requests", "↔", "Corrections"],
  ["leaderboard", "♜", "Leaderboard"],
  ["activity", "◷", "Activity"],
];
let data = { students: [], requests: [], alerts: [], sessions: 0 };
const content = document.querySelector("#content");
const escapeHtml = (value) =>
  String(value).replace(
    /[&<>"']/g,
    (c) =>
      ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;" })[
        c
      ],
  );
const percent = (n) => Number(n).toFixed(1) + "%";
function toast(message) {
  const box = document.querySelector("#toast");
  box.textContent = message;
  box.style.display = "block";
  clearTimeout(toast.timer);
  toast.timer = setTimeout(() => (box.style.display = "none"), 6500);
}
async function api(values) {
  const response = await fetch("/api/action", {
    method: "POST",
    body: new URLSearchParams(values),
  });
  const result = await response.json();
  if (!response.ok) throw Error(result.error);
  return result;
}
async function refresh() {
  const response = await fetch("/api/state");
  if (!response.ok) throw Error("Could not load records.");
  data = await response.json();
  render();
}
const empty = (message) => html`
  <div class="empty">${message}</div>
`;
const title = (name, description) => html`
  <div class="page-head">
    <div class="eyebrow">ROLL CALL!! / THE CLASSROOM</div>
    <h1>${name}</h1>
    <p>${description}</p>
  </div>
`;
function studentOptions() {
  return data.students
    .map(
      (s) => html`
        <option value="${s.roll}">${escapeHtml(s.name)} · ${s.roll}</option>
      `,
    )
    .join("");
}
function leaders() {
  return [...data.students].sort(
    (a, b) =>
      b.streak - a.streak || b.percentage - a.percentage || a.roll - b.roll,
  );
}
function miniStudent(s, index) {
  return html`
    <div class="row">
      <span class="avatar">${index + 1}</span>
      <div class="grow">
        <b>${escapeHtml(s.name)}</b>
        <br />
        <small>Roll ${s.roll}</small>
      </div>
      <span class="badge hot">✦ ${s.streak} streak</span>
    </div>
  `;
}
function studentTable(students, mark = false) {
  if (!students.length)
    return empty("No students yet. Add your first classmate in Students.");
  return html`
    <div class="table-wrap">
      <table>
        <thead>
          <tr>
            <th>STUDENT</th>
            <th>${mark ? "SESSION " + (data.sessions + 1) : "ATTENDANCE"}</th>
            <th>${mark ? "" : "STREAK"}</th>
            <th>${mark ? "" : "BONUS"}</th>
          </tr>
        </thead>
        <tbody>
          ${students
            .map(
              (s) => html`
                <tr>
                  <td>
                    <b>${escapeHtml(s.name)}</b>
                    <small>Roll ${s.roll}</small>
                  </td>
                  <td>
                    ${mark
                      ? html`
                          <select
                            aria-label="Attendance for ${escapeHtml(s.name)}"
                            name="s${data.students.indexOf(s)}"
                            required
                          >
                            <option value="">Choose status</option>
                            <option value="1">Present</option>
                            <option value="0">Absent</option>
                            <option value="1">
                              Excused before · full credit
                            </option>
                            <option value="0.5">
                              Excused after · half credit
                            </option>
                          </select>
                        `
                      : html`
                          <span
                            class="badge ${data.sessions && s.percentage < 75
                              ? "risk"
                              : ""}"
                          >
                            ${data.sessions
                              ? percent(s.percentage)
                              : "No sessions"}
                          </span>
                          <div class="progress">
                            <i style="width:${s.percentage}%"></i>
                          </div>
                        `}
                  </td>
                  <td>${mark ? "" : s.streak + " ✦"}</td>
                  <td>${mark ? "" : s.bonus.toFixed(1)}</td>
                </tr>
              `,
            )
            .join("")}
        </tbody>
      </table>
    </div>
  `;
}
// Each page is a small template rather than a component framework.
function render() {
  const page = location.hash.slice(1) || "home";
  document.querySelector("nav").innerHTML = pages
    .map(
      ([id, icon, label]) => html`
        <a
          href="#${id}"
          class="${id === page ? "active" : ""}"
          ${id === page ? 'aria-current="page"' : ""}
        >
          <b>${icon}</b>
          ${label}
        </a>
      `,
    )
    .join("");
  if (page === "home") {
    const average = data.students.length
      ? data.students.reduce((n, s) => n + s.percentage, 0) /
        data.students.length
      : 0;
    content.innerHTML = html`
      <section class="hero">
        <h1 class="hero-wordmark" aria-label="ROLLCALL!!">
          <!-- A single ink silhouette joins the white letters into a sticker. -->
          <svg viewBox="0 0 684 167" aria-hidden="true" focusable="false">
            <defs>
              <path id="logo-l" d="M0 0 H26 V51 H58 V75 H0 Z" />
              <path id="logo-bang" d="M0 0 H26 L23 47 H4 Z M4 55 H23 V75 H4 Z" />
              <g id="rollcall-letters" fill-rule="evenodd">
                <path transform="translate(24 60) rotate(-12)" d="M0 0 H37 Q66 0 66 26 Q66 40 54 47 L71 75 H41 L26 51 V75 H0 Z M26 19 V34 H35 Q42 34 42 26 Q42 19 35 19 Z" />
                <path transform="translate(90 43) rotate(-9)" d="M36 0 Q72 0 72 38 Q72 76 36 76 Q0 76 0 38 Q0 0 36 0 Z M36 24 Q25 24 25 38 Q25 52 36 52 Q47 52 47 38 Q47 24 36 24 Z" />
                <use href="#logo-l" transform="translate(166 33) rotate(-6)" />
                <use href="#logo-l" transform="translate(231 27) rotate(-3)" />
                <path transform="translate(297 24)" d="M67 6 L62 30 Q51 23 41 23 Q26 23 26 38 Q26 53 41 53 Q53 53 64 45 L67 69 Q53 77 37 77 Q0 77 0 39 Q0 0 38 0 Q55 0 67 6 Z" />
                <path transform="translate(371 25) rotate(3)" d="M21 0 H54 L78 75 H50 L47 64 H27 L24 75 H-2 Z M37 24 L31 46 H43 Z" />
                <use href="#logo-l" transform="translate(453 30) rotate(6)" />
                <use href="#logo-l" transform="translate(522 37) rotate(9)" />
                <use href="#logo-bang" transform="translate(591 48) rotate(11)" />
                <use href="#logo-bang" transform="translate(628 55) rotate(14)" />
              </g>
            </defs>
            <g fill="#0b0b0b" stroke="#0b0b0b" stroke-linejoin="round">
              <use href="#rollcall-letters" transform="translate(6 11)" stroke-width="27" />
              <use href="#rollcall-letters" stroke-width="21" />
            </g>
            <use href="#rollcall-letters" fill="white" />
          </svg>
        </h1>
        <p id="tagline">Attendance in an alternate universe.</p>
        <button onclick="location.hash='attendance'">
          Let’s take attendance ↗
        </button>
      </section>
      <section class="stats">
        <div class="stat">
          <span>THE CLASS CREW</span>
          <strong>
            ${data.students.length}
            <small>/ 100</small>
          </strong>
        </div>
        <div class="stat">
          <span>SESSIONS TOGETHER</span>
          <strong>${data.sessions}</strong>
        </div>
        <div class="stat">
          <span>CLASS ATTENDANCE</span>
          <strong>${percent(average)}</strong>
        </div>
      </section>
      <section class="columns">
        <div class="card">
          <div class="card-head">
            <h2>The show-up club ✦</h2>
            <a href="#leaderboard">Full leaderboard ↗</a>
          </div>
          <p class="note">
            Small habits. Big streaks. Keep your full-credit run going.
          </p>
          ${leaders().slice(0, 3).map(miniStudent).join("") ||
          empty("Your first streak starts with your first session.")}
        </div>
        <div class="card pink">
          <div class="eyebrow">A LITTLE BREATHING ROOM</div>
          <h2>Can I miss that class?</h2>
          <p>
            Check your buffer before you make plans. Your 75% target, made a
            little less mysterious.
          </p>
          <button onclick="location.hash='companion'">
            Meet your leave companion ↗
          </button>
        </div>
      </section>
    `;
  } else if (page === "students")
    content.innerHTML =
      title("Meet the class.", "A name, a roll number, a fresh start.") +
      html`
        <div class="card">
          <form data-action="add">
            <label>
              Full name
              <input
                name="name"
                required
                maxlength="100"
                placeholder="e.g. Aiman"
              />
            </label>
            <label>
              Roll number
              <input
                name="roll"
                type="number"
                min="1"
                max="2147483647"
                required
                placeholder="e.g. 101"
              />
            </label>
            <button>Add student +</button>
          </form>
          <p class="note">
            New students start with zero credit for previously recorded
            sessions.
          </p>
          <input
            id="search"
            aria-label="Search students"
            placeholder="Search name or roll number…"
          />
          <div id="student-list">${studentTable(data.students)}</div>
        </div>
      `;
  else if (page === "attendance")
    content.innerHTML =
      title(
        "Everybody here?",
        "Choose a status for each student, then save the complete session.",
      ) +
      html`
        <div class="card">
          <form data-action="attendance" style="display:block">
            ${studentTable(data.students, true)}${data.students.length
              ? '<p class="note">Present and excused before class earn 1 credit. Excused after earns 0.5. Absent earns 0.</p><button>Save session ' +
                (data.sessions + 1) +
                " ✓</button>"
              : ""}
          </form>
        </div>
      `;
  else if (page === "summary")
    content.innerHTML =
      title("The bigger picture.", "75% is the target. Every session counts.") +
      html`
        <div class="card">${studentTable(data.students)}</div>
      `;
  else if (page === "companion")
    content.innerHTML =
      title(
        "Make room for life.",
        "Explore your attendance buffer. These estimates never change your records.",
      ) +
      html`
        <div class="card pink">
          <h2>Your leave companion ✦</h2>
          <form data-action="forecast">
            <label>
              Student
              <select name="roll" required>
                ${studentOptions()}
              </select>
            </label>
            <label>
              Classes you might miss
              <input
                name="skip"
                type="number"
                value="1"
                min="1"
                max="500"
                required
              />
            </label>
            <button>Check my buffer ↗</button>
          </form>
          <div id="forecast" class="result">
            Pick a student and explore a what-if.
          </div>
          <p class="note">
            Based on a 75% target and full credit for future attended classes.
            This is an estimate, not leave approval.
          </p>
        </div>
      `;
  else if (page === "leaderboard")
    content.innerHTML =
      title(
        "The show-up club.",
        "A little consistency deserves a little celebration.",
      ) +
      html`
        <p class="note">
          Streak = consecutive full-credit sessions, including excused-before
          sessions. Half credit or absence breaks the run. Ties use attendance
          percentage, then roll number.
        </p>
        <div class="podium">
          ${leaders()
            .slice(0, 3)
            .map(
              (s, i) => html`
                <div class="card">
                  <span class="rank-number">NO. 0${i + 1}</span>
                  <strong>✦ ${s.streak}</strong>
                  <h2>${escapeHtml(s.name)}</h2>
                  <small>sessions in a row · ${percent(s.percentage)}</small>
                </div>
              `,
            )
            .join("")}
        </div>
        <div class="card">
          ${leaders().map(miniStudent).join("") ||
          empty("Add students and mark a session to start the club.")}
          <hr />
          <h2>Consistency bonus</h2>
          <p class="note">
            Awards the top five by attendance percentage, using the original C++
            ranking. Each award adds to their existing points.
          </p>
          <form data-action="bonus">
            <label>
              Points per student
              <input
                type="number"
                name="bonus"
                value="1"
                min="0.1"
                max="5"
                step="0.1"
                required
              />
            </label>
            <button>Award bonus points ✦</button>
          </form>
        </div>
      `;
  else if (page === "requests")
    content.innerHTML =
      title(
        "Let’s set it straight.",
        "Submit a correction, then review it with your teacher.",
      ) +
      html`
        <div class="card">
          <form data-action="request">
            <label>
              Student
              <select name="roll" required>
                ${studentOptions()}
              </select>
            </label>
            <label>
              Session
              <input
                name="session"
                type="number"
                min="1"
                max="${data.sessions}"
                required
              />
            </label>
            <label>
              Application timing
              <select name="timing">
                <option>BEFORE</option>
                <option>AFTER</option>
              </select>
            </label>
            <label>
              Reason
              <input name="reason" required maxlength="300" />
            </label>
            <button>Submit request</button>
          </form>
          <p class="note">
            Supervised classroom use: this version has no account or role
            authentication.
          </p>
          ${data.requests
            .map(
              (r) => html`
                <div class="row">
                  <div class="grow">
                    <b>Roll ${r.roll} · Session ${r.session}</b>
                    <p>${escapeHtml(r.reason)}</p>
                    <small>${r.timing} class · ${r.status}</small>
                  </div>
                  ${r.status === "PENDING"
                    ? html`
                        <div class="actions">
                          <button
                            data-review="${r.id}"
                            data-decision="APPROVED"
                          >
                            Approve
                          </button>
                          <button
                            class="quiet"
                            data-review="${r.id}"
                            data-decision="REJECTED"
                          >
                            Reject
                          </button>
                        </div>
                      `
                    : ""}
                </div>
              `,
            )
            .join("") || empty("All clear. No correction requests yet.")}
        </div>
      `;
  else if (page === "activity")
    content.innerHTML =
      title(
        "The classroom journal.",
        "The latest ten saved activity messages.",
      ) +
      html`
        <div class="card">
          ${[...data.alerts]
            .reverse()
            .map(
              (a) => html`
                <div class="row">
                  <span>↗</span>
                  <span>${escapeHtml(a)}</span>
                </div>
              `,
            )
            .join("") || empty("Your classroom story starts here.")}
        </div>
      `;
  else {
    location.hash = "home";
    return;
  }
  document.querySelector("#search")?.addEventListener("input", (event) => {
    const text = event.target.value.toLowerCase();
    document.querySelector("#student-list").innerHTML = studentTable(
      data.students.filter(
        (s) =>
          s.name.toLowerCase().includes(text) || String(s.roll).includes(text),
      ),
    );
  });
}
// One shared form handler prevents accidental double submissions while saving.
content.addEventListener("submit", async (event) => {
  event.preventDefault();
  const form = event.target,
    button = form.querySelector("button");
  if (button.disabled) return;
  button.disabled = true;
  try {
    const values = Object.fromEntries(new FormData(form));
    values.action = form.dataset.action;
    const result = await api(values);
    if (values.action === "forecast")
      document.querySelector("#forecast").textContent =
        `After skipping: ${percent(result.projected)}\nSafe classes to miss: ${result.safe}\nConsecutive classes to reach 75%: ${result.recovery}`;
    else {
      await refresh();
      toast("Saved. You’re all set ✓");
    }
  } catch (error) {
    toast(error.message);
  } finally {
    button.disabled = false;
  }
});
content.addEventListener("click", async (event) => {
  const button = event.target.closest("[data-review]");
  if (!button) return;
  button.disabled = true;
  try {
    await api({
      action: "review",
      id: button.dataset.review,
      decision: button.dataset.decision,
    });
    await refresh();
    toast("Review saved.");
  } catch (error) {
    toast(error.message);
    button.disabled = false;
  }
});
window.addEventListener("hashchange", render);
document.querySelector("#quit").onclick = async () => {
  try {
    await fetch("/api/quit", { method: "POST" });
    content.innerHTML = title(
      "See you next class!",
      "Roll Call has stopped. You can close this window.",
    );
  } catch (error) {
    toast(error.message);
  }
};
const taglines = [
  "Attendance in an alternate universe.",
  "SIRRR, I AMM PRESENTT!",
  "A student-friendly attendance system.",
  "Proxy? You don’t need one now.",
  "A better attendance system than your usual university.",
];
let taglineIndex = 0;
setInterval(() => {
  const tagline = document.querySelector("#tagline");
  if (tagline && !matchMedia("(prefers-reduced-motion: reduce)").matches)
    tagline.textContent = taglines[++taglineIndex % taglines.length];
}, 5000);
refresh().catch((error) => {
  content.innerHTML = title("Couldn’t connect.", escapeHtml(error.message));
  toast("Open Roll Call.exe to start the desktop app.");
});
