# 📲 Bluetooth HC-05 Display Control Guide

## 🔧 Setup Instructions

1. **Install App**  
   Download **Bluetooth Terminal HC-05** from the Play Store on your Android device.

2. **Pair HC-05 Module**  
   Go to your phone’s Bluetooth settings and **connect to HC-05** (do this outside the app).

3. **Open the App**  
   Launch the **Bluetooth Terminal HC-05** app and pair it with the HC-05 device.

---

## 💬 Command Reference

| **Command** | **Function** |
|------------|--------------|
| `jam!` | Display current time and date |
| `suhu` | Display temperature and humidity |
| `teks[some text]` | Show scrolling text (e.g., `teksHalo apa kabar dunia !!`) |
| `alar[hhmm][soundCode]` | Set alarm (e.g., `alar073529` → 07:35 with sound 29) |
| `play[trackNumber]` | Play song (e.g., `play33`) |
| `next` | Play next song |
| `prev` | Play previous song |
| `stop` | Stop playing song |
| `paus` | Pause song |
| `star` | Resume song |
| `time[ssmmhhDyDDMMYY]` | Set time/date (e.g., `time21351903111225` → 19:35:21, 11/12/25, Tuesday) |
| `volu[value]` | Set volume (e.g., `volu25` → volume level 25; valid range: 5–30, default: 15) |
| `sped[xxx]` | Set scroll speed (e.g., `sped089` or `sped159`) |
| `mute` | Mute the DFRobot mini player |

---

## 📌 Notes

- **Volume Range**: Valid values are 5–30. Values outside this range default to 15.
- **Scroll Speed**: Must be a 3-digit number.
- **Alarm & Song Codes**: Refer to your device's sound and track code list for valid entries.
