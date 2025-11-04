#include <iostream>
#include <fstream>
#include <cmath>
#include <limits> 
#include <string>  
#include <cctype> 
#include <stdexcept> 
#include <iomanip> 
// test
//  0-------
using namespace std;

// new functions
void showAdminMenu();
void showUserMenu();
void findResult(int userRole); 
void showFAQ();
void showFAQUser();
int loginUser();
void registerUser();

// check the input
template<typename T>
T getValidatedInput(const std::string& prompt) {
    T value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            if (std::cin.peek() == '\n' || std::cin.peek() == EOF) {
                return value;
            }
        }
        
        std::cout << "INCORRECT INPUT. PLease enter again and press Enter.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// main calculations
void findResult(int userRole) {
    char repeatChoice = 'y';
    
    // check the input of double
    auto get_double_input = [&](const std::string& prompt, double& value) -> bool {
        std::string inputStr;
        while (true) {
            std::cout << prompt;
            if (!(std::cin >> inputStr)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            
            // check for 'q' (only for Admin)
            if (userRole == 1 && std::tolower(inputStr[0]) == 'q' && inputStr.length() == 1) {
                std::cout << "Restarting input...\n"; 
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return false; 
            }

            try {
                size_t pos;
                value = std::stod(inputStr, &pos);
                if (pos == inputStr.length()) { 
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
                    return true;
                }
            } catch (const std::exception& e) {
                
            }

            std::cout << "INCORRECT INPUT. PLease enter again only the correct number";
            if (userRole == 1) std::cout << " or 'q'";
            std::cout << ".\n";
        }
    };
    
    // check the input of int
    auto get_int_input = [&](const std::string& prompt, int& value) -> bool {
        std::string inputStr;
        while (true) {
            std::cout << prompt;
            if (!(std::cin >> inputStr)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            
            // check for 'q'
            if (userRole == 1 && std::tolower(inputStr[0]) == 'q' && inputStr.length() == 1) {
                 std::cout << "Restarting input...\n"; 
                 std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return false; 
            }

            try {
                size_t pos;
                value = std::stoi(inputStr, &pos);
                if (pos == inputStr.length()) {
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
                    return true;
                }
            } catch (const std::exception& e) {
            }

            std::cout << "INCORRECT INPUT. PLease enter again only the correct number";
            if (userRole == 1) std::cout << " or 'q'";
            std::cout << ".\n";
        }
    };


    // main cycle of calculations
    do {

        double min_x = 0.0; 
        double max_x = 0.0; 
        double step_x = 0.0; 
        int n_limit = 0; 
        int calc_mode = 2; 
        bool input_cancelled = false;

        std::cout << "\n--- CACLULATIONS OF FUNCTION ---\n";
        
        if (userRole == 1) { 
            std::cout << "--- HINT: To restart entering the values, please enter 'q'. ---\n";
        }
        
        bool mode_ok = false; 
        while (!mode_ok) { 
            std::cout << "\nPLease choose the type of calculations:\n"; 
            std::cout << "1. Calculations for one point x\n"; 
            std::cout << "2. Calculations for a range (from min_x to max_x)\n"; 
            int temp_mode = getValidatedInput<int>("Please, enter 1 or 2: "); 
            if (temp_mode == 1 || temp_mode == 2) { 
                calc_mode = temp_mode; 
                mode_ok = true; 
            } else { 
                std::cout << "INCORRECT INPUT. Please try again:\n"; 
            }
        } 
        
        // --- Min X та Max X ---
        bool range_ok = false; 
        while (!range_ok) { 
            
            if (calc_mode == 1) {
                double single_x;
                if (!get_double_input("Please enter x: ", single_x)) {
                    input_cancelled = true; 
                    break;
                }
                min_x = single_x;
                max_x = single_x;
                step_x = 0.0;
                std::cout << "Calculations in one point: x = " << min_x << ".\n";
                range_ok = true;
            } 
            else {
                if (!get_double_input("Please enter min for x: ", min_x)) {input_cancelled = true; break;}
                if (!get_double_input("Please enter max for x: ", max_x)) {input_cancelled = true; break;}

                if (min_x > max_x) { 
                    std::cout << "ERROR: Min value can't be bigger than max value. Please try again:\n"; 
                } else if (min_x == max_x) { 
                    calc_mode = 1; // go to mode 1 (calc in one point)
                    step_x = 0.0;
                    std::cout << "Min x = Max x. Calculations in one point.\n"; 
                    range_ok = true;
                } else {
                    // min_x < max_x
                    range_ok = true;
                }
            }
        }
        
        if (input_cancelled) continue;
        if (calc_mode == 2) { 
            bool step_ok = false;
            while (!step_ok) {
                if (!get_double_input("Please enter step for x (step has to be bigger than 0): ", step_x)) {input_cancelled = true; break;}
                
                if (step_x <= 0.0) { 
                    std::cout << "ERROR: Step has to be bigger that 0. PLease try again:\n"; 
                } else {
                    step_ok = true;
                }
            }
        }
        
        if (input_cancelled) continue;
        bool n_ok = false; 
        
        int required_min_n = 1;
        if (max_x >= -2.0) {
            required_min_n = 4;
        }

        while (!n_ok) { 
            if (!get_int_input("Please enter an integer n, (n >= " + std::to_string(required_min_n) + "): ", n_limit)) {
                input_cancelled = true; 
                break;
            } 
            
            if (n_limit < required_min_n) {
                std::cout << "ERROR: n has to be an integer and >= " << required_min_n << ". Please try again.\n"; 
            } else {
                n_ok = true;
            }
        }

        if (input_cancelled) continue;

        std::cout << "\n-------------------------------------------------\n"; 
        std::cout << "| " << std::setw(10) << "x" << " | " << std::setw(20) << "y(x)" << " |\n"; 
        std::cout << "-------------------------------------------------\n"; 
        double current_x = min_x; 
        
        while (true) { 

            double x = current_x; 
            double y = 0.0; 
            
            if (x < -2.0) { 
                y = 1.0;
                int upper_i = n_limit + 1; 

                for (int i = 1; i <= upper_i; ++i) { 
                    double term = (double)i - (x * x) / (double)i - 3.0; 
                    y *= term; 
                }
            }
            else { 
                y = 1.0;
                int upper_j = n_limit; 
                int upper_i_sum = n_limit - 2; 

                for (int j = 1; j <= upper_j; ++j) { 
                    
                    double sum_i = 0.0; 

                    if (upper_i_sum >= 2) { 
                        for (int i = 2; i <= upper_i_sum; ++i) { 
                            double term = (2.0 * i * x) + ((double)i + 1.0) / (4.0 * (double)j * (double)j); 
                            sum_i += term; 
                        }
                    } else { 
                        
                    }
                    
                    y *= sum_i; 
                }
            }

            // current x
            std::cout << "| " << std::setw(10) << std::fixed << std::setprecision(6) << x << " | " 
                      << std::setw(20) << std::fixed << std::setprecision(10) << y << " |\n"; 
            
            if (step_x == 0.0) { 
                break;
            }
            
            current_x += step_x;
            
            if (current_x > max_x + 1e-9) { 
                 break; 
            }
        } 
        
        std::cout << "-------------------------------------------------\n"; 
        
        std::cout << "Would you like to calculate again? (Y/N): ";
        while (!(std::cin >> repeatChoice) || (std::tolower(repeatChoice) != 'y' && std::tolower(repeatChoice) != 'n')) {
            std::cout << "INCORRECT INPUT. Please enter 'Y' (yes) або 'N' (no): ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
    } while (std::tolower(repeatChoice) == 'y');
}

void showFAQ() {
    int faqChoice;
    while (true) {
        std::cout << "\n--- 'FAQ' ---\n";
        std::cout << "1. How to use it\n";
        std::cout << "2. Explanation of the calulations\n";
        std::cout << "3. About the author\n";
        std::cout << "4. BACK\n";
        
        faqChoice = getValidatedInput<int>("Please enter the number: ");

        switch (faqChoice) {
            case 1:
                std::cout << "\nTo use the program please follow the instructions on the console. Enter the correct numbers and press 'enter'.\n";
                break;
            case 2:
                std::cout << "\nΣ and can be called as 'summation notation'. ∏ and can be called as 'product notation'.\n";
                break;
            case 3:
                std::cout <<"\n The program is developed by Polina Rahulina, student of KN-225e\n";
                break; 
            case 4:
                std::cout << "-----------------------------------\n";
                return;
            default:
                std::cout << "Incorrect choice. Please try again.\n";
        }
        if (faqChoice >= 1 && faqChoice <= 3) {
            std::cout << "-----------------------------------\n";
        }
    }
}

void showFAQUser() {
    int faqChoice;
    while (true) {
        std::cout << "\n--- 'FAQ' ---\n";
        std::cout << "1. How to use it\n";
        std::cout << "2. BACK\n";
        
        faqChoice = getValidatedInput<int>("Please enter the number: ");

        switch (faqChoice) {
            case 1:
                std::cout << "\nTo use the program please follow the instructions on the console. Enter the correct numbers and press 'enter'.\n";
                std::cout << "-----------------------------------\n";
                break;
            case 2:
                return;
            default:
                std::cout << "Incorrect choice. Please try again.\n";
        }
    }
}

void showAdminMenu() {
    int adminChoice = 0;
    while (adminChoice != 3) { 
        std::cout << "\n--- ADMIN MENU ---\n";
        std::cout << "1. Find the result\n";
        std::cout << "2. Help\n";
        std::cout << "3. Quit\n";
        
        adminChoice = getValidatedInput<int>("Please enter the number: ");

        if (adminChoice == 1) { 
            findResult(1); 
        } else if (adminChoice == 2) { 
            showFAQ();
        } else if (adminChoice == 3) { 
            std::cout << "\nQuiting admin mode.\n";
        } else {
            std::cout << "Incorrect choice.\n";
        }
    }
}

void showUserMenu() {
    int userChoice = 0;
    while (userChoice != 3) {
        std::cout << "\n--- USER MENU ---\n";
        std::cout << "1. Find the result\n";
        std::cout << "2. Help\n";
        std::cout << "3. Quit\n";
        
        userChoice = getValidatedInput<int>("Please enter the number: ");

        switch (userChoice) {
            case 1:
                findResult(2); 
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
    }
}



// Sign up ------------------------------------------------------------------------------------
void registerUser() {
    std::string username, password;
    char adminChoice;
    int role = 2; // Default is User

    std::cout << "\n--- SIGN UP ---" << std::endl;
    std::cout << "Please enter user name: ";
    std::cin >> username; 
    std::cout << "Please enter the passcode: ";
    std::cin >> password; 

    // Ask if they want to be admin
    std::cout << "Do you want to register this account as an ADMIN? (Y/N): ";
    while (!(std::cin >> adminChoice) || (std::tolower(adminChoice) != 'y' && std::tolower(adminChoice) != 'n')) {
        std::cout << "Invalid input. Please enter 'Y' for yes or 'N' for no: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    // Clear buffer after Y/N input
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 

    if (std::tolower(adminChoice) == 'y') {
        role = 1; // Admin role
        std::cout << "Account registered with ADMIN privileges (Role: 1).\n";
    } else { // User role
        std::cout << "Account registered with USER privileges (Role: 2).\n";
    }

    // Open file to add info
    std::ofstream usersFile("users.txt", std::ios::app); 
    if (usersFile.is_open()) {
        usersFile << username << " " << password << " " << role << "\n"; // Store role
        usersFile.close();
        std::cout << "Registration is successful! Now you can log in.\n";
    } else {
        std::cerr << "Error: couldn't open the file 'users.txt' for writing.\n";
    }
}

// Log in ---------------------------------------------------------------------------------------
int loginUser() {
    std::string username, password;
    std::cout << "\n--- LOG IN ---\n";
    std::cout << "Please enter user name: ";
    std::cin >> username; 
    std::cout << "Please enter the passcode: ";
    std::cin >> password; 

    // Open the file to get info
    std::ifstream usersFile("users.txt"); 
    if (usersFile.is_open()) {
        std::string fileUsername, filePassword;
        int fileRole = 2; // Default to user if role is missing or invalid
        
        // Read username, password, and role
        while (usersFile >> fileUsername >> filePassword >> fileRole) { 
            if (fileUsername == username && filePassword == password) {
                usersFile.close();
                return fileRole; // Return the stored role (1 for Admin, 2 for User)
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
        std::cout << "1. Authentication (Log in / Sign up)\n";
        std::cout << "2. Calculate (User/Guest Mode)\n"; 
        std::cout << "3. Quit\n";
        
        choice = getValidatedInput<int>("Please, enter the number: ");

        if (choice == 1) {
            std::cout << "\n--- AUTHENTICATION ---\n";
            std::cout << "1. Log in\n";
            std::cout << "2. Sign up\n";
            std::cout << "3. Back\n";
            
            int authChoice = getValidatedInput<int>("Please enter the number: ");
            
            if (authChoice == 1) {
                int userRole = loginUser();
                if (userRole == 1) {
                    showAdminMenu(); // Admin
                } else if (userRole == 2) {
                    showUserMenu(); // User
                } else {
                    std::cout << "Incorrect user name or passcode. Please try again.\n";
                }
            } else if (authChoice == 2) {
                registerUser();
            } else if (authChoice == 3) {
                
            } else {
                std::cout << "Incorrect choice. Please try again.\n";
            }
        } else if (choice == 2) { 
     
            showUserMenu(); 
        } else if (choice == 3) {
            std::cout << "\nExiting the program...\n";
            break;
        } else {
            std::cout << "Incorrect choice. Please try again.\n";
        }
    } while (choice != 3);

    return 0;
}
