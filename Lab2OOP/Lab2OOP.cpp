#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <iomanip>
#include <Windows.h>
using namespace std;


class Ingredient {
private:
    string name;
    double amount;   
    double price;    

public:
    Ingredient() {}
    Ingredient(string n, double a, double p)
        : name(n), amount(a), price(p) {
    }

    double getCost() const {
        return amount * price;
    }

    string getName() const { return name; }
    double getAmount() const { return amount; }
    double getPrice() const { return price; }

    void print() const {
        cout << left << setw(15) << name
            << setw(10) << amount
            << setw(10) << price
            << setw(10) << getCost() << endl;
    }

   
    void saveToFile(ofstream& out) const {
        out << name << ";" << amount << ";" << price << endl;
    }

   
    static Ingredient loadFromLine(const string& line) {
        string n;
        double a, p;
        size_t pos1 = line.find(';');
        size_t pos2 = line.find(';', pos1 + 1);

        n = line.substr(0, pos1);
        a = stod(line.substr(pos1 + 1, pos2 - pos1 - 1));
        p = stod(line.substr(pos2 + 1));

        return Ingredient(n, a, p);
    }
};


class Recipe {
private:
    string name;
    vector<Ingredient> ingredients;

public:
    Recipe(string n) : name(n) {}

    void addIngredient(const Ingredient& ing) {
        ingredients.push_back(ing);
    }

    double totalCost() const {
        double sum = 0;
        for (auto& i : ingredients)
            sum += i.getCost();
        return sum;
    }

    void print() const {
        cout << "\nРецепт: " << name << endl;
        cout << left << setw(15) << "Назва"
            << setw(10) << "К-сть"
            << setw(10) << "Ціна"
            << setw(10) << "Вартість" << endl;
        cout << "--------------------------------------\n";
        for (auto& i : ingredients)
            i.print();
        cout << "--------------------------------------\n";
        cout << "Загальна вартість: " << totalCost() << " грн\n";
    }

    
    void saveToFile(const string& filename) const {
        ofstream out(filename, ios::app);
        out << "Рецепт:" << name << endl;
        for (auto& i : ingredients)
            i.saveToFile(out);
        out << "КінецьРецепту" << endl;
        out.close();
    }

    
    static void findRecipeInFile(const string& filename, const string& recipeName) {
        ifstream in(filename);
        if (!in.is_open()) {
            cout << "Не вдалося відкрити файл.\n";
            return;
        }

        string line;
        bool found = false;

        while (getline(in, line)) {
            if (line == "Рецепт:" + recipeName) {
                found = true;
                cout << "\nЗнайдено рецепт '" << recipeName << "':\n";
                cout << left << setw(15) << "Назва"
                    << setw(10) << "К-сть"
                    << setw(10) << "Ціна"
                    << setw(10) << "Вартість" << endl;
                cout << "--------------------------------------\n";
                while (getline(in, line) && line != "КінецьРецепту") {
                    Ingredient ing = Ingredient::loadFromLine(line);
                    ing.print();
                }
                break;
            }
        }

        if (!found)
            cout << "Рецепт '" << recipeName << "' не знайдено у файлі.\n";

        in.close();
    }
};

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    Recipe kyivCake("Торт Київський");

    kyivCake.addIngredient(Ingredient("Борошно", 0.5, 25.0));    
    kyivCake.addIngredient(Ingredient("Цукор", 0.3, 30.0));
    kyivCake.addIngredient(Ingredient("Яйця", 5, 4.5));
    kyivCake.addIngredient(Ingredient("Горіхи", 0.2, 150.0));
    kyivCake.addIngredient(Ingredient("Масло", 0.25, 80.0));
    kyivCake.addIngredient(Ingredient("Молоко", 0.2, 35.0));

    kyivCake.print();

    string filename = "recipes.txt";
    kyivCake.saveToFile(filename);

    cout << "\nРецепт збережено у файл '" << filename << "'.\n";

    // Пошук рецепта у файлі
    cout << "\n=== ПОШУК РЕЦЕПТА У ФАЙЛІ ===\n";
    Recipe::findRecipeInFile(filename, "Торт Київський");

    return 0;
}
