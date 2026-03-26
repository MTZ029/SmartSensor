# Smart Rescue Sensor App

A Flutter application for monitoring remote area hazards using Arduino-based sensors.

## Features

- **Real-time Sensor Monitoring**: View live data from temperature, gas, and motion sensors.
- **Alert System**: Receive immediate notifications when sensor readings exceed safety thresholds.
- **SOS Button**: Send emergency alerts with GPS coordinates.
- **Alert History**: Review past alerts with timestamps and details.
- **Dual Connectivity**: Connect via Bluetooth (BLE) or Firebase (Wi-Fi).
- **Secure Authentication**: Email/password login with optional fingerprint authentication.

## Getting Started

### Prerequisites

- Flutter SDK (3.7.0 or higher)
- Android Studio / VS Code
- Android device (Android 8.0+) or iOS device

### Installation

1. Clone this repository
2. Navigate to the project directory
3. Install dependencies:
   ```
   flutter pub get
   ```
4. Run the app:
   ```
   flutter run
   ```

## Arduino Setup

The app connects to an Arduino device equipped with:
- MPU6050 accelerometer/gyroscope sensor (for temperature and motion detection)
- Vibration sensor (simulating gas detection for demo purposes)
- HC-05/HC-06 Bluetooth module

1. Connect the sensors to your Arduino board
2. Upload the `arduino_sensor_code.ino` file to your Arduino
3. Pair your phone with the Arduino's Bluetooth module
4. Connect from the app's settings screen

## Firebase Setup (Optional)

For Wi-Fi connectivity:

1. Create a Firebase project
2. Add your app to the Firebase project
3. Enable Firebase Authentication and Realtime Database
4. Add your `google-services.json` file to the `android/app` directory
5. Configure your Arduino to send data to Firebase (requires Wi-Fi module)

## Screenshots

[Screenshots will be added here]

## License

This project is licensed under the MIT License - see the LICENSE file for details.
