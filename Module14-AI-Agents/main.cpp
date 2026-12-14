#include <iostream>
#include <limits>
#include <string>

#include "InventoryAgent.h"
#include "InventorySystem.h"

int getMenuChoice()
{
    while (true)
    {
        std::cout << "\n============================================================\n";
        std::cout << "                    MODULE 14 MENU\n";
        std::cout << "============================================================\n";
        std::cout << "1. View Inventory\n";
        std::cout << "2. View AI Agent Design\n";
        std::cout << "3. Run Agent Inventory Analysis\n";
        std::cout << "4. Run Agent Goal / Human Approval Demo\n";
        std::cout << "5. Exit\n";
        std::cout << "Selection: ";

        int choice = 0;
        if (std::cin >> choice && choice >= 1 && choice <= 5)
        {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return choice;
        }

        std::cout << "Invalid input. Enter a number from 1 to 5.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int main()
{
    InventorySystem inventory;
    InventoryAgent agent(inventory);

    std::cout << "============================================================\n";
    std::cout << "          INVENTORY MANAGER - MODULE 14\n";
    std::cout << "                  C++ & AI Agents\n";
    std::cout << "============================================================\n";
    std::cout << "Industry: Business / Inventory Operations\n";
    std::cout << "Prototype: Inventory Operations AI Agent\n";

    bool running = true;
    while (running)
    {
        int choice = getMenuChoice();

        switch (choice)
        {
            case 1:
                inventory.displayInventory();
                break;

            case 2:
                agent.showDesign();
                break;

            case 3:
                agent.analyzeInventory();
                break;

            case 4:
                agent.runGoal(
                    "Review inventory and prepare a safe restock recommendation."
                );
                break;

            case 5:
                std::cout << "Closing Module 14 AI Agent prototype...\n";
                running = false;
                break;
        }
    }

    return 0;
}
