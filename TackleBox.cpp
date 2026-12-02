// Jordan Figueroa Pompa
// COP 2006 - Programming I
// Track fishing tackle, restocking costs, and trip packing.

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int SIZE = 30;

class Tackle {
public:
    string name;
    int type;
    int qty;
    int target;
    int packed;
    double price;

    double value() {
        return qty * price;
    }
};

double getNum(string prompt, double min, double max, bool whole) {
    double num;
    string rest;

    while (true) {
        cout << prompt;

        try {
            if (!(cin >> num)) {
                if (cin.eof()) {
                    throw 0;
                }
                cin.clear();
                getline(cin, rest);
                throw "Enter a number.";
            }

            getline(cin, rest);
            for (int i = 0; i < (int)rest.length(); i++) {
                if (rest[i] != ' ' && rest[i] != '\t' && rest[i] != '\r') {
                    throw "Enter one number at a time.";
                }
            }

            if (num < min || num > max) {
                cout << "Enter a value from " << min << " to " << max;
                cout << ".\n";
            }
            else if (whole && num != (int)num) {
                cout << "Enter a whole number.\n";
            }
            else {
                return num;
            }
        }
        catch (const char* msg) {
            cout << msg << '\n';
        }
    }
}

string getName(string prompt) {
    string name;
    bool hasText;
    bool valid;

    while (true) {
        cout << prompt;
        if (!getline(cin, name)) {
            throw 0;
        }

        if (name.length() > 0 &&
            (name[0] == ' ' || name[name.length() - 1] == ' ')) {
            cout << "Do not start or end the name with spaces.\n";
            continue;
        }

        hasText = false;
        valid = true;
        for (int i = 0; i < (int)name.length(); i++) {
            if (name[i] != ' ') {
                hasText = true;
            }
            if (name[i] < ' ' || name[i] > '~') {
                valid = false;
            }
        }

        if (hasText && valid && name.length() <= 24) {
            return name;
        }
        cout << "Use 1 to 24 letters, numbers, spaces, or symbols.\n";
    }
}

string typeName(int type) {
    if (type == 1) {
        return "Hook";
    }
    else if (type == 2) {
        return "Lure";
    }
    else if (type == 3) {
        return "Sinker";
    }
    else if (type == 4) {
        return "Line";
    }
    return "Other";
}

void showTypes() {
    cout << "1. Hook\n";
    cout << "2. Lure\n";
    cout << "3. Sinker\n";
    cout << "4. Line\n";
    cout << "5. Other\n";
}

void showHeader() {
    cout << left << setw(5) << "No.";
    cout << setw(25) << "Name";
    cout << setw(9) << "Type";
    cout << right << setw(7) << "Qty";
    cout << setw(9) << "Target";
    cout << setw(9) << "Packed";
    cout << setw(10) << "Each ($)" << '\n';
}

void showRow(Tackle item, int num) {
    cout << left << setw(5) << num;
    cout << setw(25) << item.name;
    cout << setw(9) << typeName(item.type);
    cout << right << setw(7) << item.qty;
    cout << setw(9) << item.target;
    cout << setw(9) << item.packed;
    cout << fixed << setprecision(2) << setw(10) << item.price << '\n';
    cout << defaultfloat << setprecision(6);
}

void viewBox(Tackle box[], int count) {
    if (count == 0) {
        cout << "The tackle box is empty.\n";
        return;
    }

    cout << "\nTackle in the box\n";
    showHeader();
    for (int i = 0; i < count; i++) {
        showRow(box[i], i + 1);
    }
    cout << "Item types: " << count << " of " << SIZE << '\n';
}

void showDetails(Tackle item) {
    cout << "\nName: " << item.name << '\n';
    cout << "Type: " << typeName(item.type) << '\n';
    cout << "Quantity: " << item.qty << '\n';
    cout << "Restock target: " << item.target << '\n';
    cout << "Packed: " << item.packed << '\n';
    cout << fixed << setprecision(2);
    cout << "Price per unit: $" << item.price << '\n';
    cout << "Stock value: $" << item.value() << '\n';
    cout << defaultfloat << setprecision(6);
}

int chooseItem(Tackle box[], int count) {
    if (count == 0) {
        cout << "The tackle box is empty.\n";
        return -1;
    }

    viewBox(box, count);
    int num = (int)getNum("Item number (0 to cancel): ", 0, count, true);
    return num - 1;
}

int addItem(Tackle box[], int count) {
    if (count == SIZE) {
        cout << "The box is full. Remove an item type first.\n";
        return count;
    }

    string name = getName("Item name: ");
    for (int i = 0; i < count; i++) {
        if (box[i].name == name) {
            cout << "That name already exists. Use Change quantity.\n";
            return count;
        }
    }

    showTypes();
    int type = (int)getNum("Type: ", 1, 5, true);
    int qty = (int)getNum("Quantity on hand: ", 0, 9999, true);
    int target = (int)getNum("Restock target: ", 0, 9999, true);
    double price = getNum("Price per unit ($): ", 0, 9999, false);
    price = (int)(price * 100 + 0.5) / 100.0;

    box[count].name = name;
    box[count].type = type;
    box[count].qty = qty;
    box[count].target = target;
    box[count].price = price;
    box[count].packed = 0;

    cout << "Item added.\n";
    return count + 1;
}

void searchBox(Tackle box[], int count) {
    if (count == 0) {
        cout << "The tackle box is empty.\n";
        return;
    }

    cout << "\n1. Search by exact name\n";
    cout << "2. Show one tackle type\n";
    cout << "3. Show items with no stock\n";
    cout << "0. Back\n";
    int choice = (int)getNum("Choice: ", 0, 3, true);
    if (choice == 0) {
        return;
    }

    string name;
    int type = 0;
    int found = 0;
    if (choice == 1) {
        name = getName("Exact name (same capitalization): ");
    }
    else if (choice == 2) {
        showTypes();
        type = (int)getNum("Type: ", 1, 5, true);
    }

    for (int i = 0; i < count; i++) {
        bool match = false;
        if (choice == 1 && box[i].name == name) {
            match = true;
        }
        else if (choice == 2 && box[i].type == type) {
            match = true;
        }
        else if (choice == 3 && box[i].qty == 0) {
            match = true;
        }

        if (match) {
            if (found == 0) {
                showHeader();
            }
            showRow(box[i], i + 1);
            found++;
        }
    }

    if (found == 0) {
        cout << "No matching items.\n";
    }
    else {
        cout << "Matches: " << found << '\n';
    }
}

void changeQty(Tackle box[], int count) {
    int pos = chooseItem(box, count);
    if (pos == -1) {
        return;
    }

    Tackle* item = &box[pos];
    cout << "\n1. Add purchased tackle\n";
    cout << "2. Record used or lost tackle\n";
    cout << "3. Correct the quantity\n";
    cout << "0. Back\n";
    int choice = (int)getNum("Choice: ", 0, 3, true);
    if (choice == 0) {
        return;
    }

    if (choice == 1) {
        if (item->qty == 9999) {
            cout << "This item is at the quantity limit.\n";
            return;
        }
        int num = (int)getNum("Amount to add: ", 1, 9999 - item->qty, true);
        item->qty = item->qty + num;
    }
    else if (choice == 2) {
        if (item->qty == 0) {
            cout << "There is no stock to use.\n";
            return;
        }
        int num = (int)getNum("Amount used or lost: ", 1, item->qty, true);
        item->qty = item->qty - num;
    }
    else {
        item->qty = (int)getNum("Correct quantity: ", 0, 9999, true);
    }

    if (item->packed > item->qty) {
        item->packed = item->qty;
        cout << "Packed quantity reduced to match available stock.\n";
    }
    cout << "Quantity updated.\n";
    showDetails(*item);
}

void editItem(Tackle box[], int count) {
    int pos = chooseItem(box, count);
    if (pos == -1) {
        return;
    }

    Tackle* item = &box[pos];
    int choice = -1;
    while (choice != 0) {
        showDetails(*item);
        cout << "\n1. Change name\n";
        cout << "2. Change tackle type\n";
        cout << "3. Change restock target\n";
        cout << "4. Change unit price\n";
        cout << "0. Back\n";
        choice = (int)getNum("Choice: ", 0, 4, true);

        if (choice == 1) {
            string name = getName("New name: ");
            bool taken = false;
            for (int i = 0; i < count; i++) {
                if (i != pos && box[i].name == name) {
                    taken = true;
                }
            }
            if (taken) {
                cout << "That name already exists.\n";
            }
            else {
                item->name = name;
                cout << "Name updated.\n";
            }
        }
        else if (choice == 2) {
            showTypes();
            item->type = (int)getNum("New type: ", 1, 5, true);
            cout << "Type updated.\n";
        }
        else if (choice == 3) {
            item->target = (int)getNum("New target: ", 0, 9999, true);
            cout << "Target updated.\n";
        }
        else if (choice == 4) {
            double price = getNum("New price per unit ($): ", 0, 9999, false);
            item->price = (int)(price * 100 + 0.5) / 100.0;
            cout << "Price updated.\n";
        }
    }
}

int removeItem(Tackle box[], int count) {
    int pos = chooseItem(box, count);
    if (pos == -1) {
        return count;
    }

    cout << "Remove " << box[pos].name << "?\n";
    int choice = (int)getNum("1 = remove, 0 = cancel: ", 0, 1, true);
    if (choice == 0) {
        cout << "Removal cancelled.\n";
        return count;
    }

    for (int i = pos; i < count - 1; i++) {
        box[i] = box[i + 1];
    }
    cout << "Item removed. Item numbers now follow the new list.\n";
    return count - 1;
}

void restockList(Tackle box[], int count) {
    if (count == 0) {
        cout << "The tackle box is empty.\n";
        return;
    }

    int types = 0;
    int units = 0;
    double total = 0;
    cout << "\nRestock list\n";
    cout << left << setw(25) << "Name";
    cout << right << setw(8) << "Need";
    cout << setw(12) << "Cost ($)" << '\n';
    cout << fixed << setprecision(2);

    for (int i = 0; i < count; i++) {
        if (box[i].qty < box[i].target) {
            int need = box[i].target - box[i].qty;
            double cost = need * box[i].price;
            cout << left << setw(25) << box[i].name;
            cout << right << setw(8) << need;
            cout << setw(12) << cost << '\n';
            types++;
            units = units + need;
            total = total + cost;
        }
    }

    if (types == 0) {
        cout << "All items meet their restock targets.\n";
        cout << defaultfloat << setprecision(6);
        return;
    }

    cout << "Item types to restock: " << types << '\n';
    cout << "Units needed: " << units << '\n';
    cout << "Estimated cost: $" << total << '\n';
    cout << "Estimate uses your unit prices, before tax.\n";
    cout << defaultfloat << setprecision(6);
    int choice = (int)getNum("Check a budget? 1 = yes, 0 = no: ", 0, 1, true);
    if (choice == 0) {
        return;
    }

    double budget = getNum("Budget ($): ", 0, 100000, false);
    budget = (int)(budget * 100 + 0.5) / 100.0;
    cout << fixed << setprecision(2);
    if (budget + 0.00001 >= total) {
        double left = budget - total;
        if (left < 0) {
            left = 0;
        }
        cout << "Within budget. Remaining: $" << left << '\n';
    }
    else {
        cout << "Over budget by $" << total - budget << '\n';
    }
    cout << defaultfloat << setprecision(6);
}

void viewPacked(Tackle box[], int count) {
    int units = 0;
    int types = 0;
    double total = 0;
    cout << "\nPacked for the trip\n";

    for (int i = 0; i < count; i++) {
        if (box[i].packed > 0) {
            if (types == 0) {
                cout << left << setw(25) << "Name";
                cout << right << setw(9) << "Packed";
                cout << setw(12) << "Value ($)" << '\n';
            }
            double value = box[i].packed * box[i].price;
            cout << left << setw(25) << box[i].name;
            cout << right << setw(9) << box[i].packed;
            cout << fixed << setprecision(2) << setw(12) << value << '\n';
            units = units + box[i].packed;
            total = total + value;
            types++;
        }
    }

    if (types == 0) {
        cout << "Nothing is packed yet.\n";
    }
    else {
        cout << "Packed item types: " << types << '\n';
        cout << "Packed units: " << units << '\n';
        cout << "Packed value: $" << total << '\n';
    }
    cout << defaultfloat << setprecision(6);
}

void packTrip(Tackle box[], int count) {
    if (count == 0) {
        cout << "The tackle box is empty.\n";
        return;
    }

    int choice = -1;
    while (choice != 0) {
        cout << "\nTrip packing\n";
        cout << "Packed units remain part of your stock.\n";
        cout << "1. Set packed quantity\n";
        cout << "2. View packed list\n";
        cout << "3. Unpack one item\n";
        cout << "4. Clear the packed list\n";
        cout << "0. Back\n";
        choice = (int)getNum("Choice: ", 0, 4, true);

        if (choice == 1) {
            int pos = chooseItem(box, count);
            if (pos != -1) {
                Tackle* item = &box[pos];
                item->packed = (int)getNum("Quantity to pack: ",
                                          0, item->qty, true);
                cout << "Packed quantity updated.\n";
            }
        }
        else if (choice == 2) {
            viewPacked(box, count);
        }
        else if (choice == 3) {
            int pos = chooseItem(box, count);
            if (pos != -1) {
                if (box[pos].packed == 0) {
                    cout << "That item is not packed.\n";
                }
                else {
                    box[pos].packed = 0;
                    cout << "Item unpacked.\n";
                }
            }
        }
        else if (choice == 4) {
            int answer = (int)getNum("Clear packing? 1 = yes, 0 = no: ",
                                     0, 1, true);
            if (answer == 1) {
                for (int i = 0; i < count; i++) {
                    box[i].packed = 0;
                }
                cout << "Packed list cleared. Stock quantities did not change.";
                cout << '\n';
            }
            else {
                cout << "Packing kept.\n";
            }
        }
    }
}

void showSummary(Tackle box[], int count) {
    if (count == 0) {
        cout << "The tackle box is empty.\n";
        return;
    }

    int units = 0;
    int packed = 0;
    int low = 0;
    int empty = 0;
    int best = 0;
    double total = 0;
    double restock = 0;
    double packedValue = 0;
    for (int i = 0; i < count; i++) {
        units = units + box[i].qty;
        packed = packed + box[i].packed;
        total = total + box[i].value();
        packedValue = packedValue + box[i].packed * box[i].price;
        if (box[i].qty == 0) {
            empty++;
        }
        if (box[i].qty < box[i].target) {
            low++;
            restock = restock + (box[i].target - box[i].qty) * box[i].price;
        }
        if (box[i].value() > box[best].value()) {
            best = i;
        }
    }

    cout << "\nBox summary\n";
    cout << "Item types: " << count << '\n';
    cout << "Space for more types: " << SIZE - count << '\n';
    cout << "Total units: " << units << '\n';
    cout << "Packed units: " << packed << '\n';
    cout << "Unpacked units: " << units - packed << '\n';
    cout << "Types below target: " << low << '\n';
    cout << "Types with no stock: " << empty << '\n';
    cout << fixed << setprecision(2);
    cout << "Stock value: $" << total << '\n';
    cout << "Packed value: $" << packedValue << '\n';
    cout << "Restock estimate: $" << restock << '\n';
    cout << "Largest stock value: " << box[best].name;
    cout << " ($" << box[best].value() << ")\n";
    cout << "If values tie, the first item is shown.\n";

    cout << "\nTotals by tackle type\n";
    cout << left << setw(10) << "Type";
    cout << right << setw(9) << "Entries";
    cout << setw(10) << "Units";
    cout << setw(9) << "Packed";
    cout << setw(15) << "Value ($)" << '\n';

    for (int type = 1; type <= 5; type++) {
        int entries = 0;
        int qty = 0;
        int bag = 0;
        double value = 0;
        for (int i = 0; i < count; i++) {
            if (box[i].type == type) {
                entries++;
                qty = qty + box[i].qty;
                bag = bag + box[i].packed;
                value = value + box[i].value();
            }
        }
        cout << left << setw(10) << typeName(type);
        cout << right << setw(9) << entries;
        cout << setw(10) << qty;
        cout << setw(9) << bag;
        cout << setw(15) << value << '\n';
    }
    cout << defaultfloat << setprecision(6);
}

int main() {
    Tackle box[SIZE];
    int count = 0;
    int choice = -1;

    cout << "Fishing Tackle Box Tracker\n";
    cout << "Data is kept only while the program is open.\n";
    cout << "Count individual pieces, or spools for fishing line.\n";
    try {
        while (choice != 0) {
            cout << "\n1. Add tackle\n";
            cout << "2. View tackle\n";
            cout << "3. Search and filter\n";
            cout << "4. Change quantity\n";
            cout << "5. Edit tackle\n";
            cout << "6. Remove tackle\n";
            cout << "7. Restock list\n";
            cout << "8. Pack for a trip\n";
            cout << "9. Box summary\n";
            cout << "0. Exit\n";
            choice = (int)getNum("Choice: ", 0, 9, true);

            if (choice == 1) {
                count = addItem(box, count);
            }
            else if (choice == 2) {
                viewBox(box, count);
            }
            else if (choice == 3) {
                searchBox(box, count);
            }
            else if (choice == 4) {
                changeQty(box, count);
            }
            else if (choice == 5) {
                editItem(box, count);
            }
            else if (choice == 6) {
                count = removeItem(box, count);
            }
            else if (choice == 7) {
                restockList(box, count);
            }
            else if (choice == 8) {
                packTrip(box, count);
            }
            else if (choice == 9) {
                showSummary(box, count);
            }
        }
    }
    catch (int) {
        cout << "\nInput ended.\n";
    }
    cout << "Goodbye.\n";
    return 0;
}
