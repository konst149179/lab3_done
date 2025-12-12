#include <iostream>
#include <windows.h>
#include <clocale>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>
#undef max
//туть
class TarifStrategy {
public:
    //туть
    virtual float get_cost() = 0;
    virtual std::string get_destination() = 0;
    virtual float get_price() = 0;
    virtual void update_price(float new_price) = 0;
    virtual void update_discount(float new_discount) = 0;
};

class DefaultTarif : public TarifStrategy {
private:
    std::string destination;
    float price;
public:
    DefaultTarif(std::string dest, float p) {
        destination = dest;
        price = p;
    }
    //туть
    float get_cost() override {
        return price;
    }

    std::string get_destination() override {
        return destination;
    }

    float get_price() override {
        return price;
    }

    void update_price(float new_price) override {
        price = new_price;
    }

    void update_discount(float new_discount) override {
    }
};

class DiscountTarif : public TarifStrategy {
private:
    std::string destination;
    float price;
    float discount;
public:
    DiscountTarif(std::string dest, float p, float disc) {
        destination = dest;
        price = p;
        discount = disc;
    }

    float get_cost() override {
        return price * (1 - discount / 100);
    }

    std::string get_destination() override {
        return destination;
    }

    float get_price() override {
        return price * (1 - discount / 100);
    }

    void update_price(float new_price) override {
        price = new_price;
    }

    void update_discount(float new_discount) override {
        discount = new_discount;
    }
};

class RailwayStation {
private:
    static RailwayStation* instance;

    RailwayStation() {
        initialize_default_tarifs();
    }

    std::vector<TarifStrategy*> tarifs;

    void initialize_default_tarifs() {
        tarifs.push_back(new DefaultTarif("Moscow", 1500));
        tarifs.push_back(new DefaultTarif("Saint Petersburg", 1200));
        tarifs.push_back(new DefaultTarif("Kazan", 800));
        tarifs.push_back(new DiscountTarif("Sochi", 2000, 10));
        tarifs.push_back(new DiscountTarif("Ekaterinburg", 900, 5));
        tarifs.push_back(new DefaultTarif("Novosibirsk", 2500));
        tarifs.push_back(new DiscountTarif("Krasnodar", 1100, 15));
        tarifs.push_back(new DefaultTarif("Rostov", 950));
        tarifs.push_back(new DiscountTarif("Samara", 700, 8));
        tarifs.push_back(new DefaultTarif("Ufa", 850));
    }

public:
    static RailwayStation* getInstance() {
        if (instance == nullptr) {
            instance = new RailwayStation();
        }
        return instance;
    }

    void add_tarif_no_discount(std::string destination, float price) {
        if (destination == "" or price <= 0) {
            std::cout << "Error! Incorrect values!" << std::endl;
            return;
        }
        tarifs.push_back(new DefaultTarif(destination, price));
        std::cout << "Added tariff to '" << destination << "' without discount, price: " << price << std::endl;
    }

    void add_tarif_with_discount(std::string destination, float price, float discount) {
        if (destination == "" or price <= 0 or discount < 0 or discount > 100) {
            std::cout << "Error! Incorrect values!" << std::endl;
            return;
        }
        tarifs.push_back(new DiscountTarif(destination, price, discount));
        std::cout << "Added tariff to '" << destination << "' with discount " << discount
            << "%, original price: " << price << ", discounted price: " << price * (1 - discount / 100) << std::endl;
    }

    void update_tarif_price(std::string destination, float new_price) {
        if (new_price <= 0) {
            std::cout << "Error! Invalid price!" << std::endl;
            return;
        }

        bool found = false;
        for (auto tarif : tarifs) {
            if (tarif->get_destination() == destination) {
                float old_price = tarif->get_price();
                tarif->update_price(new_price);
                std::cout << "Updated price for '" << destination << "' from " << old_price << " to " << new_price << std::endl;
                found = true;
                break;
            }
        }

        if (!found) {
            std::cout << "Error! Destination '" << destination << "' not found!" << std::endl;
        }
    }

    void update_tarif_discount(std::string destination, float new_discount) {
        if (new_discount < 0 || new_discount > 100) {
            std::cout << "Error! Invalid discount value!" << std::endl;
            return;
        }

        bool found = false;
        for (auto tarif : tarifs) {
            if (tarif->get_destination() == destination) {
                DiscountTarif* discount_tarif = dynamic_cast<DiscountTarif*>(tarif);
                if (discount_tarif != nullptr) {
                    discount_tarif->update_discount(new_discount);
                    std::cout << "Updated discount for '" << destination << "' to " << new_discount << "%" << std::endl;
                    found = true;
                    break;
                }
                else {
                    std::cout << "Error! '" << destination << "' is not a discount tariff!" << std::endl;
                    found = true;
                    break;
                }
            }
        }

        if (!found) {
            std::cout << "Error! Destination '" << destination << "' not found!" << std::endl;
        }
    }

    void find_min_cost_destination() {
        if (tarifs.empty()) {
            std::cout << "No available tariffs!" << std::endl;
            return;
        }

        float min_cost = tarifs[0]->get_cost();
        std::string min_destination = tarifs[0]->get_destination();

        for (int i = 1; i < tarifs.size(); i++) {
            float current_cost = tarifs[i]->get_cost();
            if (current_cost < min_cost) {
                min_cost = current_cost;
                min_destination = tarifs[i]->get_destination();
            }
        }

        std::cout << "Destination with minimum cost: '" << min_destination
            << "' cost: " << min_cost << std::endl;
    }

    void print_tarifs() {
        if (tarifs.empty()) {
            std::cout << "No available tariffs!" << std::endl;
            return;
        }

        std::cout << "All tariffs list:" << std::endl;
        for (int i = 0; i < tarifs.size(); i++) {
            std::cout << "Destination: '" << tarifs[i]->get_destination()
                << "', cost: " << tarifs[i]->get_cost() << std::endl;
        }
    }

    void print_initial_state() {
        std::cout << "Railway station is working!" << std::endl;
        std::cout << "Default tariffs initialized!" << std::endl;
        print_tarifs();
    }

    ~RailwayStation() {
        std::cout << "RailwayStation destructor" << std::endl;
        for (auto tarif : tarifs) {
            delete tarif;
        }
        std::cout << "Deleted tariffs: " << tarifs.size() << std::endl;
    }
};

RailwayStation* RailwayStation::instance = nullptr;

void print_menu() {
    std::cout << "\n=== Railway Station Menu ===" << std::endl;
    std::cout << "0 - Add tariff without discount" << std::endl;
    std::cout << "1 - Add tariff with discount" << std::endl;
    std::cout << "2 - Update price for destination" << std::endl;
    std::cout << "3 - Update discount for destination" << std::endl;
    std::cout << "4 - Print all tariffs" << std::endl;
    std::cout << "5 - Find destination with minimum cost" << std::endl;
    std::cout << "6 - Show initial state" << std::endl;
    std::cout << "7 - Exit" << std::endl;
    std::cout << "=============================" << std::endl;
    std::cout << "Enter your choice: ";
}

int get_integer_input() {
    std::string input;
    std::getline(std::cin, input);

    if (input.empty()) {
        return -1;
    }

    for (char c : input) {
        if (!isdigit(c)) {
            return -1;
        }
    }

    int value = std::stoi(input);
    return value;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    std::locale::global(std::locale("Russian_Russia.1251"));

    RailwayStation* station_1 = RailwayStation::getInstance();

    print_menu();

    while (true) {
        int choice = get_integer_input();

        if (choice == -1 || choice < 0 || choice > 7) {
            std::cout << "Error! Please enter an integer number from 0 to 7 only!" << std::endl;
            print_menu();
            continue;
        }
        //switch-case
        switch (choice) {
        case 0: {
            std::string destination;
            float price;
            std::cout << "Destination: ";
            std::cin >> destination;
            std::cout << "Tariff price: ";
            std::cin >> price;
            if (std::cin.fail() || price <= 0) {
                std::cout << "Error! Incorrect price." << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            else {
                station_1->add_tarif_no_discount(destination, price);
            }
            break;
        }
        case 1: {
            std::string destination;
            float price, discount;
            std::cout << "Destination: ";
            std::cin >> destination;
            std::cout << "Tariff price: ";
            std::cin >> price;
            std::cout << "Discount percentage: ";
            std::cin >> discount;
            if (std::cin.fail() || price <= 0 || discount < 0 || discount > 100) {
                std::cout << "Error! Incorrect values." << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            else {
                station_1->add_tarif_with_discount(destination, price, discount);
            }
            break;
        }
        case 2: {
            std::string destination;
            float new_price;
            std::cout << "Enter destination to update: ";
            std::cin >> destination;
            std::cout << "Enter new price: ";
            std::cin >> new_price;
            if (std::cin.fail() || new_price <= 0) {
                std::cout << "Error! Incorrect price." << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            else {
                station_1->update_tarif_price(destination, new_price);
            }
            break;
        }
        case 3: {
            std::string destination;
            float new_discount;
            std::cout << "Enter destination to update discount: ";
            std::cin >> destination;
            std::cout << "Enter new discount: ";
            std::cin >> new_discount;
            if (std::cin.fail() || new_discount < 0 || new_discount > 100) {
                std::cout << "Error! Incorrect discount value." << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            else {
                station_1->update_tarif_discount(destination, new_discount);
            }
            break;
        }
        case 4:
            station_1->print_tarifs();
            break;
        case 5:
            station_1->find_min_cost_destination();
            break;
        case 6:
            station_1->print_initial_state();
            break;
        case 7:
            std::cout << "Final tariffs list:" << std::endl;
            station_1->print_tarifs();
            std::cout << std::endl;
            station_1->find_min_cost_destination();
            delete station_1;
            return 0;
        default:
            std::cout << "Error! Wrong choice. Please try again." << std::endl;
            break;
        }

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        print_menu();
    }

    return 0;
}