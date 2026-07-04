const api = "http://localhost:3000";

// ======== UTIL ========
function showPage(id) {
    document.querySelectorAll('.page').forEach(page => page.classList.add('hidden'));
    document.getElementById(id).classList.remove('hidden');
}

function tampil(data, outputId) {
    document.getElementById(outputId).textContent = JSON.stringify(data, null, 2);
}

// ======== TURNAMEN ========
function tambahTurnamen() {
    fetch(api + "/turnamen", {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({
            id: tnama.value,
            nama: tnama.value,
            game: tgame.value,
            tahun: parseInt(ttahun.value),
            lokasi: tlokasi.value
        })
    })
    .then(r => r.json())
    .then(() => showTurnamen());
}

function hapusTurnamen() {
    fetch(api + "/turnamen/" + document.getElementById("inputHapusTurnamen").value, { method: "DELETE" })
        .then(r => r.json())
        .then(data => tampil(data, "outputTurnamen"));
}

function showTurnamen() {
    fetch(api + "/turnamen")
        .then(r => r.json())
        .then(data => tampil(data, "outputTurnamen"));
}

// ======== TIM ========
function tambahTim() {
    fetch(api + "/tim", {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({
            id: cnama.value,
            nama: cnama.value,
            region: cregion.value,
            tahunBerdiri: parseInt(ctahun.value)
        })
    })
    .then(r => r.json())
    .then(() => showTim());
}

function hapusTim() {
    fetch(api + "/tim/" + document.getElementById("inputHapusTim").value, { method: "DELETE" })
        .then(r => r.json())
        .then(data => tampil(data, "outputTim"));
}

function showTim() {
    fetch(api + "/tim")
        .then(r => r.json())
        .then(data => tampil(data, "outputTim"));
}

// ======== RELASI ========
function tambahRelasi() {
    fetch(`${api}/turnamen/${rturnamen.value}/tim/${rtim.value}`, { method: "POST" })
        .then(r => r.json())
        .then(data => tampil(data, "outputRelasi"));
}

// ======== HITUNG ========
function countTim() {
    fetch(`${api}/count/tim/${inputCountTurnamen.value}`)
        .then(r => r.json())
        .then(data => tampil(data, "outputHitung"));
}

function countTurnamen() {
    fetch(`${api}/count/turnamen/${inputCountTim.value}`)
        .then(r => r.json())
        .then(data => tampil(data, "outputHitung"));
}
