# C++ Fitness Tracker

A console-based personal health and fitness management application built in C++ using Object-Oriented Programming (OOP) principles and local file handling.

## Features

- **User Authentication:** Register new accounts and log in securely via local file persistence (`users.txt`).
- **Health Metrics & Risk Assessment:** Calculates Body Mass Index (BMI) and Waist-to-Hip Ratio (WHR) with categorized health risk evaluations.
- **BMR & Weight Goal Planner:** Computes Basal Metabolic Rate (BMR) using the Mifflin-St Jeor equation and recommends daily calorie targets for weight loss, maintenance, or weight gain.
- **Dynamic Diet & Calorie Logger:** Searches an expandable food database (`food.txt`) by keyword, tracks portion quantities, and lets users add new food items on the fly.
- **Exercise Burn Calculator:** Logs calorie expenditure across preset activities (Running, Walking, Cycling, Jump Rope, Yoga) or custom workouts.
- **Hydration Tracker:** Recommends daily water intake based on body weight and evaluates hydration status.
- **Daily Summary & Profile View:** Generates a consolidated daily report showing net calories, hydration, BMI, and WHR.

## Project Structure

```text
FitnessTracker/
├── main.cpp        # Complete source code (User, Fitness, Diet, Exercise, Water classes)
├── food.txt        # Food calorie lookup database
├── users.txt       # Local user credentials store (ignored by Git)
└── .gitignore      # Excludes compiled binaries and local user credentials
