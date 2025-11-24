Mahmoud Dahlan - Marvelmind Indoor Positioning Research
-------------------------------------------------------

📅 Summer 2025 | Research @ York (RAY Program)
Supervisor: Prof. Jianguo Wang, Lassonde School of Engineering

🧠 Project Overview:
This project focuses on developing an automated indoor positioning system using Marvelmind ultrasonic beacons. The main goal is to collect real-time spatial data, perform distance observations, and enable future integration with other sensor systems such as IMU, LiDAR, and visual odometry.

📂 Folder Structure:
-------------------------------------
- Python-App/
    • Flask web app for simulating and visualizing beacon movement
    • Generates fake data for testing display and logging
    • Live 2D tracking UI on canvas

- C-App/
    • Mock C-based serial reader simulating Marvelmind modem data
    • Logs simulated observations with timestamps and quality metrics
    • Prepares for real data parsing (Windows-ready design)

- Data/
    • CSV and JSON logs of simulated beacon observations

- Docs/
    • System block diagrams
    • Research notes and technical breakdowns
    • ROH weekly summaries

📌 Key Completed Work (as of June 19, 2025):
-------------------------------------
✔️ Python Flask app to simulate beacon locations and visualize them live  
✔️ Mock serial reader in C to simulate beacon distance readings  
✔️ CSV logger for test data  
✔️ System architecture block diagram  
✔️ Reviewed Marvelmind’s official C and Android repos  
✔️ Outlined real data integration strategy  
✔️ Organized full project folder for tracking and delivery

🔜 Upcoming Tasks:
-------------------------------------
• Implement real Marvelmind serial reader in C  
• Parse and log real modem output data  
• Begin integrating live data stream into the Flask frontend  
• Expand toward least-squares adjustment & sensor fusion

📁 Submission Notes:
- This folder reflects all progress and deliverables for weeks up to June 21.
- Mock data generation and parsing logic are provided as prep for hardware access.

-------------------------------------------------------
All work authored and maintained by:
Mahmoud Dahlan
Research Assistant - Summer 2025
mahmoudmmsd10@gmail.com
