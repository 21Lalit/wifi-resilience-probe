# ESP32 Wi-Fi Resilience PoC with Arduino IDE

This lab uses an ESP32 as a Wi-Fi client. Turn off a lab hotspot and watch the ESP32 report the disconnect over USB. When the hotspot returns, use the log to measure how long the board takes to reconnect and obtain an IP address.

## 🔧 Configure Arduino IDE

You need a classic ESP32 DevKit with an ESP32-WROOM-32 module, a USB data cable, Arduino IDE 2.x, and a password-protected 2.4 GHz lab hotspot.

1. Open **File → Preferences**. Add the following URL under **Additional boards manager URLs** and click **OK**.

   ```text
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```

2. Open **Boards Manager**, search for `esp32`, and install **esp32 by Espressif Systems**. The package includes the Wi-Fi library and example used below. [Espressif installation guide](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html)
3. Connect the board by USB. Under **Tools → Board**, select **ESP32 Dev Module** for the classic DevKit. Under **Tools → Port**, select the COM port that appears when you plug in the board. [Espressif board selection guide](https://docs.espressif.com/projects/arduino-esp32/en/latest/guides/tools_menu.html)

## 📡 Upload the sketch

1. Open **File → Examples → WiFi → WiFiClientEvents**. Use **File → Save As** to save a local copy in your sketchbook. [Espressif example sketch](https://github.com/espressif/arduino-esp32/blob/3.3.2/libraries/WiFi/examples/WiFiClientEvents/WiFiClientEvents.ino)
2. In the local copy, set `ssid` and `password` to your hotspot credentials. In `setup()`, enable automatic reconnection immediately before the existing call to `WiFi.begin`.

   ```cpp
   WiFi.setAutoReconnect(true);
   WiFi.begin(ssid, password);
   ```

3. Click **Verify**, then **Upload**. Open **Tools → Serial Monitor**, select **115200 baud**, and enable timestamps. Press the board’s **EN** or **RESET** button once to see the startup log.

## 🧪 Run the recovery test

| Step | What to do | What to look for in Serial Monitor |
| --- | --- | --- |
| 1 | Start with the hotspot on. | `Connected to access point`, followed by `Obtained IP address`. |
| 2 | Turn off the lab hotspot. Keep the ESP32 powered over USB. | Record the time of the first `Disconnected from WiFi access point` message after the successful join. Subsequent failed retries belong to the same outage. |
| 3 | Turn the same hotspot back on with the same name and password. | Record the next connection time and the time the ESP32 obtains an IP address. |

The test passes when the ESP32 rejoins and obtains an IP address without a reset. For example, if it reports a disconnect at **12:00:10**, reconnects at **12:00:18**, and obtains an IP at **12:00:19**, the observed link outage is **8 seconds** and IP recovery takes **9 seconds** from the disconnect. These times illustrate the calculation.

The disconnect reason is a clue when investigating an unexpected outage. Match its timestamp to the access point’s logs to investigate the cause. [ESP32 Wi-Fi event reference](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/wifi.html)

The RTL8720DN version includes a disconnect-burst detector and an offline replay. [BW16 lab](BW16.md)
