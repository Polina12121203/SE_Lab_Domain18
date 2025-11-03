#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;

// Calculations --------------------------------------------------------------------------------
void findResult() {
    double x = 0.0;
    int n = 0;
    double y = 0.0;
    double j = 1.0;
    double i = 0.0;
    double step = 1.0;

    std::cout << "\n--- CALCULATIONS ---\n";
    std::cout << "Please enter x: ";
    std::cin >> x;
    std::cout <<"Please enter step: ";
    if (x < -2) {
        
        std::cout << "Please enter integer n: ";
        std::cin >> n;
        double y = 1.0;
        if (n < 0) {
            std::cout << "Error: n must be non-negative for this calculation." << std::endl;
            y = 0;
        } 
        else {
            for (i = 1; i <= n + 1; i= i +step) {
                y = y * (1.0 * i - (x * x) / (1.0 * i) - 3.0);
                std::cout << "y = " << y << std::endl; // show the temporar result
            }
        }
    }
    else {
        
        while (n < 4) {
            std::cout << "Please enter an integer n (bigger or equal 4): ";
            std::cin >> n;
            if (n < 4) {
                std::cout << "Error: n can't be smaller than 4." << std::endl;
            }
        }
        y = 1.0;
        for (j = 1; j <= n; j = j+step) {
            double sum_a = 0.0;
            for (i = 2; i <= (n - 2); i = i+step) {
                sum_a += (2.0 * i * x + (1.0 * i + 1.0) / (4.0 * j * j));
                std::cout << "y = " << y << std::endl; // show the temporar result

            }
            y *= sum_a;
        }
    }
    std::cout << "~~~ y = " << y << " ~~~" << std::endl; // show the result
    std::cout << "-----------------------------------\n";
}
void showFAQ() {
    int faqChoice;
    std::cout << "\n--- 'FAQ' ---\n";
    std::cout << "1. How to use it\n";
    std::cout << "2. Explanation of the calulations\n";
    std::cout << "3. About the author\n";
    std::cout << "4. BACK\n";
    std::cout << "Please enter the number: ";
    std::cin >> faqChoice;
    switch (faqChoice) {
        case 1:
            std::cout << "\nTo use the program please follow the instructions on the console. Enter the correct numbers and press 'enter'.\n";
            break;
        case 2:
            std::cout << "\nΣ and can be called as 'summation notation'. ∏ and can be called as 'product notation'.\n";
            break;
        case 3:
            std::cout <<"\n The program is developed by Polina Rahulina, student of KN-225e";
        case 4:
            return;
        default:
            std::cout << "Incorrect choice. Please try again.\n";
        }
    std::cout << "-----------------------------------\n";
}
void showFAQUser() {
    int faqChoice;
    std::cout << "\n--- 'FAQ' ---\n";
    std::cout << "1. How to use it\n";
    std::cout << "2. BACK\n";
    std::cout << "Please enter the number: ";
    std::cin >> faqChoice;
    switch (faqChoice) {
        case 1:
            std::cout << "\nTo use the program please follow the instructions on the console. Enter the correct numbers and press 'enter'.\n";
            break;
        case 2:
            return;
        default:
            std::cout << "Incorrect choice. Please try again.\n";
        }
    std::cout << "-----------------------------------\n";
}

void showAdminMenu() {
    int adminChoice;
    std::cout << "\n--- ADMIN MENU ---\n";
    std::cout << "1. Work with the data\n";
    std::cout << "2. Find the result\n";
    std::cout << "3. Help\n";
    std::cout << "4. Quit\n";
    std::cout << "Please enter the number: ";
    std::cin >> adminChoice;
    if (adminChoice==1) {
        std::cout << "--- WORK WITH DATA ---\n";
        std::cout << "1. Enter data\n";
        std::cout << "2. Edit data\n";
        std::cout << "3. Delete data\n";
        std::cout << "Please enter the number: ";
        int dataChoice;
        std::cin >> dataChoice;
        if (dataChoice == 1) std::cout << "Entering the data....\n";
        else if (dataChoice == 2) std::cout << "Editing the data...'.\n";
        else if (dataChoice == 3) std::cout << "Deleting data'.\n";
        else std::cout << "Incorrect choice.\n";            

    }
    else {
        if (adminChoice==2){
            findResult();
        }
        else{
            if (adminChoice == 3){
                showFAQ();

            }
            else{
                if (adminChoice==4){
                    std::cout << "Quiting admin mode.\n";

                }
                else{
                    std::cout << "error\n";
                }
            }
        }
    }
    showAdminMenu();
}

void showUserMenu() {
    int userChoice;
    std::cout << "\n--- MENU ---\n";
    std::cout << "1. Find the result\n";
    std::cout << "2. Help\n";
    std::cout << "3. Quit\n";
    std::cout << "Please enter the number: ";
    std::cin >> userChoice;
    
    switch (userChoice) {
        case 1:
            findResult();
            break;
        case 2:
            showFAQUser();
            break;
        case 3:
            std::cout << "QUITING....\n";
            return;
        default:
            std::cout << "Incorrect choice.\n";
    }
    showUserMenu();
    }

    // Sign up ------------------------------------------------------------------------------------
void registerUser() {
    std::string username, password;
    std::cout << "\n--- SIGN UP ---" << std::endl;
    std::cout << "Please enter user name: ";
    std::cin >> username;
    std::cout << "Please enter the passcode: ";
    std::cin >> password;

    std::ofstream usersFile("users.txt", std::ios::app); // Open file to add info
    if (usersFile.is_open()) {
        usersFile << username << " " << password << "\n";
        usersFile.close();
        std::cout << "Registration is successful! Now you can log in.\n";
    } else {
        std::cerr << "Error: couldn't open the file 'users.txt' for writing.\n";
    }
    }

    // Log in ---------------------------------------------------------------------------------------
int loginUser() {
    std::string username, password;
    std::cout << "\n--- LOG IN ---" << std::endl;
    std::cout << "Please enter user name: ";
    std::cin >> username;
    std::cout << "Please enter the passcode: ";
    std::cin >> password;

    std::ifstream usersFile("users.txt"); // Open the file to get info
    if (usersFile.is_open()) {
        std::string fileUsername, filePassword;
        while (usersFile >> fileUsername >> filePassword) {
            if (fileUsername == username && filePassword == password) {
                usersFile.close();
                // users:
                if (username == "admin") {
                    return 1; // Admin
                } else {
                    return 2; // User
                }
            }
        }
        usersFile.close();
    } else {
        std::cerr << "Error: couldn't open the file 'users.txt' for reading.\n";
    }
    return 0; // Incorrect data
}

int main() {
    int choice;
    do {
        std::cout << "\n -----------------------";
        std::cout << "\n   Function calculator ";
        std::cout << "\n -----------------------";
        std::cout << "\n Welcome!\n";
        std::cout << "1. Log in\n";
        std::cout << "2. Sign up\n";
        std::cout << "3. Quit\n";
        std::cout << "Please, enter the number: ";
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid enter. Please try again.\n";
            continue;
        }

        if (choice == 1) {
            int userRole = loginUser();
            if (userRole == 1) {
                showAdminMenu();
            } else if (userRole == 2) {
                showUserMenu();
            } else {
                std::cout << "Incorrect user name or passcode. Please try again.\n";
            }
        } else if (choice == 2) {
            registerUser();
        } else if (choice == 3) {
            std::cout << "\nExiting the program...\n";
            break;
        } else {
            std::cout << "Incorrect choise. Please try again.\n";
        }
    } while (choice != 3);

    return 0;
}
