const express = require("express");
const { SerialPort } = require("serialport");
const { ReadlineParser } = require("@serialport/parser-readline");

const app = express();
app.use(express.static("."));
app.use(express.json());

// Serial port Arduino
const port = new SerialPort({ path: "COM5", baudRate: 9600 });
const parser = port.pipe(new ReadlineParser({ delimiter: "\n" }));

let kelembapan = 0;
let statusPompa = "MATI";

parser.on("data", (line) => {
  line = line.trim();
  if(line.startsWith("DATA:")) {
    const parts = line.substring(5).split(",");
    kelembapan = parseInt(parts[0]);
    statusPompa = parts[1] ? parts[1] : statusPompa;
    console.log(`📊 Kelembapan: ${kelembapan} | Pompa: ${statusPompa}`);
  } else {
    console.log("Serial:", line);
  }
});

// Endpoint web
app.get("/data", (req, res) => res.json({ kelembapan, status: statusPompa }));
app.get("/pompa", (req, res) => {
  const cmd = req.query.status;
  if(cmd === "HIDUP" || cmd === "MATI") {
    port.write(cmd + "\n");
    statusPompa = cmd;
    res.sendStatus(200);
  } else res.sendStatus(400);
});

app.listen(3000, () => console.log("🌐 Server jalan di http://localhost:3000"));
