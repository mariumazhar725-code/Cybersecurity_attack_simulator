#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

class Attack {
public:
    static int totalAttacks;
    static int malwareAttacks;
    static int phishingAttacks;
    static int ddosAttacks;

    virtual int generatePower() = 0;      
    virtual string getAttackName() = 0;    
    virtual void incrementCounter() = 0;   

    virtual void displayInfo() {
        cout << "\n------ ATTACK DETAILS ------\n";
        cout << "Attack Type    : " << getAttackName() << endl;
        cout << "Attack Power   : " << generatePower() << endl;
    }

    virtual ~Attack() {}

    static int generateMalwarePower() {
        return rand() % 40 + 20; 
    }

    static int generatePhishingPower() {
        return rand() % 30 + 10;
    }

    static int generateDDoSPower() {
        return rand() % 50 + 30;
    }
};

int Attack::totalAttacks = 0;
int Attack::malwareAttacks = 0;
int Attack::phishingAttacks = 0;
int Attack::ddosAttacks = 0;


class MalwareAttack : public Attack {
public:
    int generatePower() override {
        return rand() % 40 + 20; // 20-60
    }

    string getAttackName() override {
        return "Malware";
    }

    void incrementCounter() override {
        Attack::malwareAttacks++;
    }

    void displayInfo() override {
        cout << "\n------ ATTACK DETAILS ------\n";
        cout << "Attack Type    : " << getAttackName() << " [High Damage]\n";
        cout << "Attack Power   : " << generatePower() << endl;
    }
};


class PhishingAttack : public Attack {
public:
    int generatePower() override {
        return rand() % 30 + 10; 
    }

    string getAttackName() override {
        return "Phishing";
    }

    void incrementCounter() override {
        Attack::phishingAttacks++;
    }

    void displayInfo() override {
        cout << "\n------ ATTACK DETAILS ------\n";
        cout << "Attack Type    : " << getAttackName() << " [Medium Damage]\n";
        cout << "Attack Power   : " << generatePower() << endl;
    }
};


class DDoSAttack : public Attack {
public:
    int generatePower() override {
        return rand() % 50 + 30; // 30-80
    }

    string getAttackName() override {
        return "DDoS";
    }

    void incrementCounter() override {
        Attack::ddosAttacks++;
    }

    void displayInfo() override {
        cout << "\n------ ATTACK DETAILS ------\n";
        cout << "Attack Type    : " << getAttackName() << " [Very High Damage]\n";
        cout << "Attack Power   : " << generatePower() << endl;
    }
};


class System {
private:
    string serverName;
    int health;
    int securityLevel;
    bool created;
    bool firewallActive;
    bool antivirusActive;

public:
    System() {
        serverName = "";
        health = 0;
        securityLevel = 0;
        created = false;
        firewallActive = false;
        antivirusActive = false;
    }

    void createSystem() {
        cout << "Enter Server Name: ";
        cin >> serverName;

        cout << "Enter Health (1-100): ";
        cin >> health;

        cout << "Enter Security Level (1-50): ";
        cin >> securityLevel;

        created = true;

        cout << "\nSystem Created Successfully!" << endl;
    }

    void activateDefense() {
        if (!created) {
            cout << "Create system first!\n";
            return;
        }

        int choice;

        cout << "\n1. Firewall (+10 security)";
        cout << "\n2. Antivirus (+15 security)";
        cout << "\nChoose defense: ";
        cin >> choice;

        if (choice == 1) {
            if (!firewallActive) {
                securityLevel += 10;
                firewallActive = true;
                cout << "Firewall Activated!\n";
            } else {
                cout << "Firewall is already active!\n";
            }
        }
        else if (choice == 2) {
            if (!antivirusActive) {
                securityLevel += 15;
                antivirusActive = true;
                cout << "Antivirus Activated!\n";
            } else {
                cout << "Antivirus is already active!\n";
            }
        }
        else {
            cout << "Invalid choice!\n";
        }
    }

    void launchAttack() {
        if (!created) {
            cout << "Create system first!\n";
            return;
        }

        int attackChoice;
        int attackPower = 0;
        string attackName = "";

        cout << "\n===== SELECT ATTACK TYPE =====\n";
        cout << "1. Malware   (Power: 20-60) [High Damage]\n";
        cout << "2. Phishing  (Power: 10-40) [Medium Damage]\n";
        cout << "3. DDoS      (Power: 30-80) [Very High Damage]\n";
        cout << "Enter attack choice: ";
        cin >> attackChoice;

        // Polymorphism: base class pointer points to derived class object
        Attack* atk = nullptr;

        switch (attackChoice) {
            case 1:
                atk = new MalwareAttack();
                break;

            case 2:
                atk = new PhishingAttack();
                break;

            case 3:
                atk = new DDoSAttack();
                break;

            default:
                cout << "Invalid attack choice!\n";
                return;
        }

        // Polymorphic calls via base pointer
        attackPower = atk->generatePower();
        attackName  = atk->getAttackName();
        atk->incrementCounter();
        Attack::totalAttacks++;

        cout << "\n------ ATTACK DETAILS ------\n";
        cout << "Attack Type    : " << attackName << endl;
        cout << "Attack Power   : " << attackPower << endl;
        cout << "Security Level : " << securityLevel << endl;

        if (attackPower > securityLevel) {
            int damage = attackPower - securityLevel;
            health -= damage;

            if (health < 0) health = 0;

            cout << "Attack SUCCESS! Damage Dealt: " << damage << endl;
            cout << "Remaining Health: " << health << endl;
        }
        else {
            cout << "Attack BLOCKED by defenses!\n";
        }

        delete atk; 
    }

    void showStatus() {
        if (!created) {
            cout << "Create system first!\n";
            return;
        }

        cout << "\n------ SYSTEM STATUS ------\n";
        cout << "Server Name      : " << serverName << endl;
        cout << "Health           : " << health << endl;
        cout << "Security Level   : " << securityLevel << endl;
        cout << "Firewall         : " << (firewallActive ? "ACTIVE" : "INACTIVE") << endl;
        cout << "Antivirus        : " << (antivirusActive ? "ACTIVE" : "INACTIVE") << endl;
        cout << "\n------ ATTACK STATISTICS ------\n";
        cout << "Total Attacks    : " << Attack::totalAttacks << endl;
        cout << "Malware Attacks  : " << Attack::malwareAttacks << endl;
        cout << "Phishing Attacks : " << Attack::phishingAttacks << endl;
        cout << "DDoS Attacks     : " << Attack::ddosAttacks << endl;
    }

    bool isAlive() {
        return health > 0;
    }
};

int main() {

    srand(time(0));

    System sys;
    int choice;

    while (true) {

        cout << "\n===== CYBER SECURITY ATTACK SIMULATOR =====\n";
        cout << "1. Create System\n";
        cout << "2. Launch Attack\n";
        cout << "3. Activate Defense\n";
        cout << "4. Check System Status\n";
        cout << "5. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            sys.createSystem();
            break;

        case 2:
            sys.launchAttack();
            break;

        case 3:
            sys.activateDefense();
            break;

        case 4:
            sys.showStatus();
            break;

        case 5:
            cout << "Exiting Program...\n";
            return 0;

        default:
            cout << "Invalid choice!\n";
        }

        if (!sys.isAlive()) {
            cout << "\n!!! SYSTEM COMPROMISED - SERVER DOWN !!!\n";
            cout << "Total Attacks Launched: " << Attack::totalAttacks << endl;
            return 0;
        }
    }

    return 0;
}