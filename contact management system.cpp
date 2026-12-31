#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Contact {
    std::string name;
    std::string phone;
    std::string email;
};

const std::string DATA_FILE = "contacts.txt";

std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

std::string toLower(std::string s) {
    for (char& c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

bool isValidPhone(const std::string& phone) {
    if (phone.size() != 10) {
        return false;
    }
    for (char c : phone) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}

bool phoneExists(const std::vector<Contact>& contacts, const std::string& phone) {
    for (const auto& c : contacts) {
        if (c.phone == phone) {
            return true;
        }
    }
    return false;
}

void saveContacts(const std::vector<Contact>& contacts) {
    std::ofstream out(DATA_FILE);
    if (!out) {
        std::cerr << "Error: Unable to save to " << DATA_FILE << "\n";
        return;
    }
    for (const auto& c : contacts) {
        out << c.name << "|" << c.phone << "|" << c.email << "\n";
    }
}

void loadContacts(std::vector<Contact>& contacts) {
    contacts.clear();
    std::ifstream in(DATA_FILE);
    if (!in) {
        return; // File will be created on first save
    }
    std::string line;
    while (std::getline(in, line)) {
        if (trim(line).empty()) {
            continue;
        }
        std::stringstream ss(line);
        std::string name, phone, email;
        if (std::getline(ss, name, '|') &&
            std::getline(ss, phone, '|') &&
            std::getline(ss, email)) {
            contacts.push_back({trim(name), trim(phone), trim(email)});
        }
    }
}

void printTable(const std::vector<Contact>& contacts) {
    if (contacts.empty()) {
        std::cout << "No contacts found.\n";
        return;
    }

    std::vector<Contact> sorted = contacts;
    std::sort(sorted.begin(), sorted.end(), [](const Contact& a, const Contact& b) {
        return toLower(a.name) < toLower(b.name);
    });

    std::cout << "\n"
              << std::left << std::setw(4) << "#"
              << std::setw(24) << "Name"
              << std::setw(15) << "Phone"
              << std::setw(30) << "Email" << "\n";
    std::cout << std::string(73, '-') << "\n";

    for (size_t i = 0; i < sorted.size(); ++i) {
        std::cout << std::left << std::setw(4) << (i + 1)
                  << std::setw(24) << sorted[i].name.substr(0, 23)
                  << std::setw(15) << sorted[i].phone
                  << std::setw(30) << sorted[i].email.substr(0, 29) << "\n";
    }
    std::cout << "\n";
}

void addContact(std::vector<Contact>& contacts) {
    std::string name, phone, email;

    std::cout << "Enter name: ";
    std::getline(std::cin, name);
    name = trim(name);
    if (name.empty()) {
        std::cout << "Error: Name cannot be empty.\n";
        return;
    }

    std::cout << "Enter 10-digit phone: ";
    std::getline(std::cin, phone);
    phone = trim(phone);
    if (!isValidPhone(phone)) {
        std::cout << "Error: Phone number must be exactly 10 digits.\n";
        return;
    }
    if (phoneExists(contacts, phone)) {
        std::cout << "Error: A contact with this phone number already exists.\n";
        return;
    }

    std::cout << "Enter email: ";
    std::getline(std::cin, email);
    email = trim(email);

    contacts.push_back({name, phone, email});
    saveContacts(contacts);
    std::cout << "Contact added and saved.\n";
}

void searchContacts(const std::vector<Contact>& contacts) {
    std::string query;
    std::cout << "Search by name or phone: ";
    std::getline(std::cin, query);
    query = toLower(trim(query));

    std::vector<Contact> matches;
    for (const auto& c : contacts) {
        if (toLower(c.name).find(query) != std::string::npos ||
            toLower(c.phone).find(query) != std::string::npos) {
            matches.push_back(c);
        }
    }

    if (matches.empty()) {
        std::cout << "No matching contacts.\n";
    } else {
        printTable(matches);
    }
}

void deleteContact(std::vector<Contact>& contacts) {
    if (contacts.empty()) {
        std::cout << "No contacts to delete.\n";
        return;
    }

    std::string query;
    std::cout << "Enter exact phone number of contact to delete: ";
    std::getline(std::cin, query);
    query = trim(query);

    int index = -1;
    for (size_t i = 0; i < contacts.size(); ++i) {
        if (contacts[i].phone == query) {
            index = static_cast<int>(i);
            break;
        }
    }

    if (index == -1) {
        std::cout << "Contact not found.\n";
        return;
    }

    std::cout << "Delete " << contacts[index].name << " (" << contacts[index].phone << ")? (y/n): ";
    std::string confirm;
    std::getline(std::cin, confirm);
    if (!confirm.empty() && (confirm[0] == 'y' || confirm[0] == 'Y')) {
        contacts.erase(contacts.begin() + index);
        saveContacts(contacts);
        std::cout << "Contact deleted.\n";
    } else {
        std::cout << "Deletion cancelled.\n";
    }
}

int main() {
    std::vector<Contact> contacts;
    loadContacts(contacts);

    while (true) {
        std::cout << "\n=== Contact Management System ===\n"
                  << "1. Add Contact\n"
                  << "2. View All Contacts\n"
                  << "3. Search Contact\n"
                  << "4. Delete Contact\n"
                  << "5. Exit\n"
                  << "Choose an option: ";

        std::string choiceLine;
        if (!std::getline(std::cin, choiceLine)) {
            break;
        }
        choiceLine = trim(choiceLine);

        if (choiceLine == "1") {
            addContact(contacts);
        } else if (choiceLine == "2") {
            printTable(contacts);
        } else if (choiceLine == "3") {
            searchContacts(contacts);
        } else if (choiceLine == "4") {
            deleteContact(contacts);
        } else if (choiceLine == "5") {
            std::cout << "Goodbye!\n";
            break;
        } else {
            std::cout << "Invalid choice. Please enter 1-5.\n";
        }
    }

    return 0;
}

Task 5