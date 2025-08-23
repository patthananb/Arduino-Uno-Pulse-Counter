# Arduino Pulse Counter with Timer1 Interrupt

This project demonstrates how to count pulses from an external signal (such as an encoder or sensor) on an Arduino using an **external interrupt** and **Timer1**.  
The code measures the number of pulses that occur within a 100 ms interval and prints the result to the Serial Monitor.

---

## 📌 Features
- Counts pulses on **pin 2** using an external interrupt.  
- Uses **Timer1** in **CTC mode** to generate interrupts every **100 ms**.  
- Prints the number of pulses in each 100 ms interval via **Serial Monitor**.  
- Safe use of `volatile` variables for data sharing between ISRs and main loop.  

---

## ⚙️ How It Works
1. **Pulse Counting**  
   - Each rising edge on pin 2 triggers the `countPulse()` ISR.  
   - This increments a counter (`pulse_count`).  

2. **Timer1 Interval**  
   - Timer1 is configured with:  
     - CPU Clock: 16 MHz  
     - Prescaler: 64  
     - Tick rate: 250,000 ticks/sec  
     - Compare value (OCR1A): 24,999  
     - This gives an interrupt every 100 ms.  

3. **Main Loop**  
   - Every 100 ms, the Timer1 ISR copies `pulse_count` into `count_to_print`, resets `pulse_count`, and sets `ready_to_print = true`.  
   - The main loop checks `ready_to_print` and prints the pulse count.  

---

## 🔌 Hardware Setup
- Connect your pulse source (encoder, signal generator, etc.) to **Arduino pin 2**.  
- Ensure **common ground** between Arduino and the signal source.  

---

## 🖥️ Example Serial Output
****
Pulses in 100ms: 15
Pulses in 100ms: 20
Pulses in 100ms: 0
Pulses in 100ms: 32

---

## 📐 Extensions
You can calculate frequency or motor RPM based on the pulse count:

- **Frequency (Hz):**
frequency = pulse_count / 0.1
(since the interval is 0.1 s = 100 ms)

- **RPM (if pulses per revolution = PPR):**
RPM = (frequency * 60) / PPR

---

## 🛠️ Requirements
- Arduino Uno (or any ATmega328P-based board)  
- Arduino IDE installed  
- A pulse signal source (encoder, sensor, function generator, etc.)  

---

## 📄 License
This project is open-source and free to use for educational and hobby purposes.  
