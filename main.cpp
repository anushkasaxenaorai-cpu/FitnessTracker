#include<iostream>
#include<fstream>
#include<string>
#include<algorithm>
using namespace std;

/* Separation above and below */
class Seperation
{
public:
    void welcome()
    {
        cout << "\n\n----------------------------------- WELCOME TO YOUR VERY OWN ** FITNESS TRACKER ** -----------------------------------\n";
    }
    void goodbye()
    {
        cout << "\n---------STAY FIT AND HEALTHY. GOODBYE!---------\n" << endl;
    }
};

/* lowercase helper */
string lower(string s)
{
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

//---------- USER ---------- 
class User
{
    string username, password;

public:
    void registerUser()
    {
        ofstream file("users.txt", ios::app);

        cout << "Register\n";
        cout << "Username: ";
        cin >> username;

        cout << "Password: ";
        cin >> password;

        file << username << " " << password << endl;
        file.close();

        cout << "Registration successful\n";
    }

    bool loginUser()
    {
        ifstream file("users.txt");
        string u, p, fu, fp;

        cout << "Login\n";
        cout << "Username: ";
        cin >> u;

        cout << "Password: ";
        cin >> p;

        while (file >> fu >> fp)
        {
            if (u == fu && p == fp)
            {
                cout << "Login successful!!\n\n" << endl;
                file.close();
                return true;
            }
        }

        file.close();
        cout << "Invalid login\n";
        return false;
    }
};

// ---------- FITNESS (BASE CLASS) ---------- 
class Fitness
{
    string name;
    int age;
    float weight, height_ft;
    double waist, hip;
    double bmi, ratio;

public:
    void input()
    {
        cout << "Enter your name: ";
        cin >> name;

        cout << "Age: ";
        cin >> age;

        cout << "Weight(kg): ";
        cin >> weight;

        cout << "Height(ft): ";
        cin >> height_ft;

        cout << "Waist(inch): ";
        cin >> waist;

        cout << "Hip(inch): ";
        cin >> hip;

        float h = height_ft * 0.3048;
        if (h != 0)
            bmi = weight / (h * h);
        else
            bmi = 0;

        if (hip != 0)
            ratio = waist / hip;
        else
        {
            ratio = 0;
            cout << "Hip measurement can't be zero\n";
        }
    }

    void healthReport()
    {
        float h = height_ft * 0.3048;
        if (h != 0)
            bmi = weight / (h * h);

        if (hip != 0)
            ratio = waist / hip;
        else
            cout << "Hip measurement can't be zero\n";

        cout << "\nBMI = " << bmi << endl;

        if (bmi < 18.5)
            cout << "Category: Underweight\n";
        else if (bmi <= 24.9)
            cout << "Category: Normal weight\n";
        else if (bmi <= 29.9)
            cout << "Category: Overweight\n";
        else
            cout << "Category: Obese\n";

        cout << "\nWaist-Hip Ratio = " << ratio << endl;

        if (ratio < 0.85)
            cout << "Risk Factor: Low health risk\n";
        else if (ratio >= 0.85 && ratio <= 0.90)
            cout << "Risk Factor: Moderate health risk\n";
        else
            cout << "Risk Factor: High health risk\n";
    }

    void showProfile()
    {
        cout << "\n------ USER PROFILE ------\n";
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Weight: " << weight << " kg" << endl;
        cout << "Height: " << height_ft << " ft" << endl;
        cout << "Waist: " << waist << " inch" << endl;
        cout << "Hip: " << hip << " inch" << endl;
        cout << "BMI: " << bmi << endl;
        cout << "Waist-Hip Ratio: " << ratio << endl;
        cout << "--------------------------\n";
    }

    // getters
    float getWeight() { return weight; }
    float getHeightFt() { return height_ft; }
    int getAge() { return age; }
    float getBMI() { return bmi; }
    float getRatio() { return ratio; }
};

// ---------- DIET (DERIVED CLASS) ---------- 
class Diet : public Fitness
{
public:
    int foodIntake()
    {
        string keyword;
        int qty, total = 0;
        char more = 'y';

        while (more == 'y' || more == 'Y')
        {
            ifstream file("food.txt");
            string name;
            int cal;

            string foods[50];
            int calories[50];
            int count = 0;

            cout << "Food keyword: ";
            cin >> keyword;

            keyword = lower(keyword);

            while (file >> name >> cal && count < 50)
            {
                if (lower(name).find(keyword) != string::npos)
                {
                    foods[count] = name;
                    calories[count] = cal;
                    count++;
                }
            }

            file.close();

            if (count == 0)
            {
                cout << "Food not found.\n";

                string newFood;
                int newCal;

                cout << "Enter new food name: ";
                cin >> newFood;

                cout << "Enter calories: ";
                cin >> newCal;

                ofstream neww("food.txt", ios::app);
                neww << newFood << " " << newCal << endl;
                neww.close();

                cout << "Food added to database\n";

                cout << "Quantity: ";
                cin >> qty;

                total += newCal * qty;
            }
            else
            {
                cout << "\nSuggestions:\n";

                for (int i = 0; i < count; i++)
                    cout << i + 1 << " " << foods[i] << " (" << calories[i] << " cal)\n";

                int choice;
                cout << "....Select food number: ";

                if (!(cin >> choice))
                {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid input. Please enter a number.\n";
                    continue;
                }

                if (choice >= 1 && choice <= count)
                {
                    cout << "Quantity: ";
                    cin >> qty;

                    int c = calories[choice - 1] * qty;
                    cout << "Calories consumed: " << c << endl;

                    total += c;
                }
                else
                {
                    cout << "Invalid food selection\n";
                    continue;
                }
            }

            cout << "Add more food? (y/n): ";
            cin >> more;
        }

        return total;
    }
};

//---------- EXERCISE (DERIVED CLASS) ---------- 
class Exercise : public Fitness
{
public:
    int exerciseMenu()
    {
        int choice, total = 0;
        char more = 'y';

        while (more == 'y' || more == 'Y')
        {
            cout << "\nExercises\n";
            cout << "1 Running (10 cal/min)\n";
            cout << "2 Walking (5 cal/min)\n";
            cout << "3 Cycling (8 cal/min)\n";
            cout << "4 Jump Rope (12 cal/min)\n";
            cout << "5 Yoga (4 cal/min)\n";
            cout << "6 Other Exercise\n";

            cout << "Choose exercise: ";
            cin >> choice;

            int minutes;
            int burn = 0;

            if (choice >= 1 && choice <= 5)
            {
                cout << "Minutes: ";
                cin >> minutes;

                if (choice == 1) burn = 10 * minutes;
                else if (choice == 2) burn = 5 * minutes;
                else if (choice == 3) burn = 8 * minutes;
                else if (choice == 4) burn = 12 * minutes;
                else if (choice == 5) burn = 4 * minutes;

                cout << "Calories burned: " << burn << endl;
            }
            else if (choice == 6)
            {
                cout << "Enter calories burned per minute: ";
                int calPerMin;
                cin >> calPerMin;

                cout << "Minutes: ";
                cin >> minutes;

                burn = calPerMin * minutes;
                cout << "Calories burned: " << burn << endl;
            }
            else
            {
                cout << "Exercise not listed. Please choose a valid option.\n";
                continue;
            }

            total += burn;

            cout << "Add more exercise? (y/n): ";
            cin >> more;
        }

        return total;
    }
};

//---------- WATER (DERIVED CLASS) ---------- 
class Water : public Fitness
{
public:
    float waterCheck(float weight)
    {
        float suggested = weight * 0.04;
        cout << "Suggested water intake: " << suggested << " L\n";

        float drank;
        cout << "How much water did you drink today (L): ";
        cin >> drank;

        if (drank >= suggested)
            cout << "Good hydration\n";
        else
            cout << "Drink more water\n";

        return drank;
    }

    // ---------- GOAL ---------- 
    void goalSuggestion(float BMR)
    {
        int g;
        cout << "\nWeight Goal\n";
        cout << "1 Lose weight\n";
        cout << "2 Maintain weight\n";
        cout << "3 Gain weight\n";
        cout << "Choose weight goal: ";
        cin >> g;

        if (g == 1)
            cout << "Suggested calories: " << BMR - 500 << " per day\n";
        else if (g == 2)
            cout << "Suggested calories: " << BMR << " per day\n";
        else
            cout << "Suggested calories: " << BMR + 500 << " per day\n";
    }

    // ---------- BMR ---------- 
    float calculateBMR(float weight, float height_ft, int age)
    {
        int gender;
        cout << "-------------------\nGender\n1 Male\n2 Female\n3 Prefer not to say\n";
        cout << "Choose your gender: ";
        cin >> gender;

        float height_cm = height_ft * 30.48;
        float BMR;

        if (gender == 1)
            BMR = 10 * weight + 6.25 * height_cm - 5 * age + 5;
        else if (gender == 3)
            BMR = 10 * weight + 6.25 * height_cm - 5 * age + 5;
        else
            BMR = 10 * weight + 6.25 * height_cm - 5 * age - 161;

        cout << "\nSuggested Calories = " << BMR << " calories/day\n";
        return BMR;
    }

    // ---------- HEALTH TIPS ---------- 
    void showTip()
    {
        string tips[5] =
        {
            "Drink water regularly.",
            "Walk at least 30 minutes daily.",
            "Eat more vegetables and fruits.",
            "Avoid sugary drinks.",
            "Sleep 7-8 hours for better health."
        };

        cout << "--------------------------------";
        cout << "\nHealth Tips\n";
        cout << "--------------------------------\n";

        for (int i = 0; i < 5; i++)
            cout << tips[i] << endl;
    }
};

// ---------- MAIN ---------- 
int main()
{
    User u;
    Fitness f;
    Diet d;
    Exercise e;
    Water w;

    int choice;
    int totalFood = 0;
    int totalExercise = 0;
    float water = 0;

    Seperation s;
    s.welcome();

    cout << "\n1 Register\n2 Login\n";
    cout << "\nIf you are new register first otherwise login.\n";
    cout << "\nSelect option : ";
    cin >> choice;

    if (choice == 1)
    {
        u.registerUser();
        return 0;
    }

    if (!u.loginUser())
        return 0;

    f.input();

    float BMR = w.calculateBMR(f.getWeight(), f.getHeightFt(), f.getAge());

    do
    {
        cout << "=====================================================================";
        cout << "\nDashboard\n\n" << endl;
        cout << "1 Health Report \n";
        cout << "2 Food Intake\n";
        cout << "3 Exercise\n";
        cout << "4 Water Intake\n";
        cout << "5 Daily Report\n";
        cout << "6 Weight Goal\n";
        cout << "7 Health Tips\n";
        cout << "8 Profile\n";
        cout << "9 Exit\n";

        cout << "Choose an option from the dashboard: ";
        cin >> choice;
        cout << "\n---------------------------------------------------------------------\n";

        switch (choice)
        {
        case 1:
            f.healthReport();
            break;

        case 2:
            totalFood += d.foodIntake();
            break;

        case 3:
            totalExercise += e.exerciseMenu();
            break;

        case 4:
            water = w.waterCheck(f.getWeight());
            break;

        case 5:
        {
            int net = totalFood - totalExercise;

            cout << "\n------ DAILY REPORT ------\n";
            cout << "BMI: " << f.getBMI() << endl;
            cout << "WHR: " << f.getRatio() << endl;
            cout << "Food Calories: " << totalFood << endl;
            cout << "Exercise Burn: " << totalExercise << endl;
            cout << "Net Calories: " << net << endl;
            cout << "Water Drank: " << water << " L\n";
        }
        break;

        case 6:
            w.goalSuggestion(BMR);
            break;

        case 7:
            w.showTip();
            break;

        case 8:
            f.showProfile();
            break;

        case 9:
            s.goodbye();
            break;
        }

    } while (choice != 9);

    return 0;
}