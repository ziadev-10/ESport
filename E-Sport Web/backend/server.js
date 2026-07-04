const express = require("express");
const cors = require("cors");

const app = express();
app.use(cors());
app.use(express.json());

/* =====================
   MODEL (STRUCT)
===================== */

class Tim {
  constructor(namaTim, region, tahunBerdiri) {
    this.namaTim = namaTim;
    this.region = region;
    this.tahunBerdiri = tahunBerdiri;
  }
}

class Turnamen {
  constructor(namaTurnamen, game, tahun, lokasi) {
    this.namaTurnamen = namaTurnamen;
    this.game = game;
    this.tahun = tahun;
    this.lokasi = lokasi;
    this.relasi = []; // list Tim
  }
}

/* =====================
   DATA (LIST)
===================== */

let listTim = [];
let listTurnamen = [];

/* =====================
   HELPER (FIND)
===================== */

const findTim = (nama) =>
  listTim.find(t => t.namaTim === nama);

const findTurnamen = (nama) =>
  listTurnamen.find(t => t.namaTurnamen === nama);

/* =====================
   INSERT PARENT
===================== */

app.post("/turnamen", (req, res) => {
  const { namaTurnamen, game, tahun, lokasi } = req.body;
  listTurnamen.push(new Turnamen(namaTurnamen, game, tahun, lokasi));
  res.json({ pesan: "Turnamen ditambahkan" });
});

/* =====================
   INSERT CHILD
===================== */

app.post("/tim", (req, res) => {
  const { namaTim, region, tahunBerdiri } = req.body;
  listTim.push(new Tim(namaTim, region, tahunBerdiri));
  res.json({ pesan: "Tim ditambahkan" });
});

/* =====================
   INSERT RELASI
===================== */

app.post("/relasi", (req, res) => {
  const { namaTurnamen, namaTim } = req.body;
  const p = findTurnamen(namaTurnamen);
  const c = findTim(namaTim);

  if (!p || !c)
    return res.status(404).json({ pesan: "Turnamen / Tim tidak ditemukan" });

  if (p.relasi.includes(c))
    return res.json({ pesan: "Relasi sudah ada" });

  p.relasi.push(c);
  res.json({ pesan: "Relasi berhasil ditambahkan" });
});

/* =====================
   DELETE PARENT
===================== */

app.delete("/turnamen/:nama", (req, res) => {
  listTurnamen = listTurnamen.filter(
    t => t.namaTurnamen !== req.params.nama
  );
  res.json({ pesan: "Turnamen dan relasinya dihapus" });
});

/* =====================
   DELETE CHILD
===================== */

app.delete("/tim/:nama", (req, res) => {
  const nama = req.params.nama;

  listTurnamen.forEach(t => {
    t.relasi = t.relasi.filter(c => c.namaTim !== nama);
  });

  listTim = listTim.filter(t => t.namaTim !== nama);

  res.json({ pesan: "Tim dan semua relasinya dihapus" });
});

/* =====================
   DELETE RELASI
===================== */

app.delete("/relasi", (req, res) => {
  const { namaTurnamen, namaTim } = req.body;
  const p = findTurnamen(namaTurnamen);
  if (!p) return res.status(404).json({ pesan: "Turnamen tidak ditemukan" });

  p.relasi = p.relasi.filter(c => c.namaTim !== namaTim);
  res.json({ pesan: "Relasi dihapus" });
});

/* =====================
   SHOW
===================== */

app.get("/turnamen", (req, res) => res.json(listTurnamen));
app.get("/tim", (req, res) => res.json(listTim));

app.get("/turnamen/:nama/tim", (req, res) => {
  const p = findTurnamen(req.params.nama);
  if (!p) return res.status(404).json({ pesan: "Turnamen tidak ada" });
  res.json(p.relasi);
});

app.get("/tim/:nama/turnamen", (req, res) => {
  const hasil = listTurnamen.filter(t =>
    t.relasi.some(c => c.namaTim === req.params.nama)
  );
  res.json(hasil);
});

/* =====================
   COUNT
===================== */

app.get("/count/tim/:turnamen", (req, res) => {
  const p = findTurnamen(req.params.turnamen);
  res.json({ jumlah: p ? p.relasi.length : 0 });
});

app.get("/count/turnamen/:tim", (req, res) => {
  let total = 0;
  listTurnamen.forEach(t => {
    if (t.relasi.some(c => c.namaTim === req.params.tim)) total++;
  });
  res.json({ jumlah: total });
});

/* =====================
   EDIT RELASI (PINDAH)
===================== */

app.put("/relasi/pindah", (req, res) => {
  const { dari, ke, namaTim } = req.body;
  const pf = findTurnamen(dari);
  const pt = findTurnamen(ke);
  if (!pf || !pt)
    return res.status(404).json({ pesan: "Turnamen tidak ditemukan" });

  const tim = findTim(namaTim);
  pf.relasi = pf.relasi.filter(c => c.namaTim !== namaTim);
  if (!pt.relasi.includes(tim)) pt.relasi.push(tim);

  res.json({ pesan: "Relasi berhasil dipindahkan" });
});

/* =====================
   SERVER
===================== */

app.listen(3000, () =>
  console.log("Backend setara main.cpp jalan di http://localhost:3000")
);
