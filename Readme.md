# 🚦 Traffic-Aware Routing using SDN (OMNeT++)

<p align="center">
  <b>Dynamic congestion-aware routing using Software Defined Networking</b><br>
  📡 Ring Topology • 🧠 SDN Controller • 🚦 Smart Traffic Handling
</p>

---

## 📌 Overview

This project implements a **traffic-aware dynamic routing system** using **Software Defined Networking (SDN)** in a **ring topology**.

👉 When a network path becomes **congested**, the system automatically switches to an **alternative less-loaded path**, ensuring efficient and reliable packet delivery.

---

## ✨ Key Features

* 🚦 **Traffic-based Routing Decision**
* 🔁 **Automatic Path Switching**
* 🧠 **Centralized SDN Controller**
* 📊 **Real-time Traffic Monitoring**
* 📡 **Ring Network Topology**
* ⚡ **Improved Network Performance**

---

## 🧠 How It Works

```text
1. PC → sends packet
2. Router → forwards packet
3. Controller → monitors traffic
4. If congestion detected:
      → select alternative path
      → update routing table
5. Packet follows new optimal path
```

---

## 🔄 Routing Logic

```cpp
if (traffic > threshold) {
    change_route();
} else {
    continue_default_path();
}
```

---

## 🏗️ Project Structure

```
CSE-4106-main/
│── src/
│   ├── PC.cc
│   ├── Router.cc
│   ├── SDNController.cc
│   ├── messages_m.cc
│   ├── messages_m.h
│   ├── RingNetwork.ned
│   └── omnetpp.ini
│
│── simulations/
│   ├── omnetpp.ini
│   └── package.ned
│
│── Makefile
```

---

## ⚙️ Tech Stack

* 🧪 **OMNeT++** – Network Simulation
* 💻 **C++** – Core Logic
* 🌐 **NED Language** – Network Design

---

## ▶️ Getting Started

### 1️⃣ Install OMNeT++

👉 https://omnetpp.org

### 2️⃣ Import Project

* Open OMNeT++
* Go to **File → Import → Existing Project**
* Select this project folder

### 3️⃣ Build

```bash
make
```

### 4️⃣ Run Simulation

* Open `omnetpp.ini`
* Click **Run**

---

## 📊 Example Scenario

| Network Condition | System Behavior         |
| ----------------- | ----------------------- |
| ✅ Low Traffic     | Default path used       |
| 🚫 High Traffic   | Alternate path selected |

---

## 🎯 Learning Outcomes

* ✔️ SDN Architecture Understanding
* ✔️ Traffic-aware Routing
* ✔️ Congestion Control Techniques
* ✔️ OMNeT++ Simulation Skills

---

## 👨‍💻 Author

**Raihan Hossain**
CSE Student

---

## 📜 License

This project is intended for **academic and learning purposes**.

---

## ⭐ Future Improvements

* 🤖 AI-based routing (Machine Learning)
* 📊 Live traffic visualization dashboard
* 🌍 Multi-controller SDN system

---


