#include <iostream>
#include <string>
#include <vector>

struct FutureTask
{
    std::string title;
    std::string owner;
    std::string reason;
};

void displayHeader()
{
    std::cout << "=============================================\n";
    std::cout << " INVENTORY MANAGER - FUTURE DEVELOPMENT PLAN\n";
    std::cout << "=============================================\n\n";
}

void displayTasks(const std::string& heading, const std::vector<FutureTask>& tasks)
{
    std::cout << heading << "\n";
    std::cout << std::string(heading.size(), '-') << "\n";

    for (std::size_t i = 0; i < tasks.size(); ++i)
    {
        std::cout << (i + 1) << ". " << tasks[i].title << "\n";
        std::cout << "   Responsibility: " << tasks[i].owner << "\n";
        std::cout << "   Why: " << tasks[i].reason << "\n\n";
    }
}

void displayWorkflow()
{
    std::cout << "Future Development Workflow\n";
    std::cout << "---------------------------\n";
    std::cout << "1. Define the problem\n";
    std::cout << "2. Design the application\n";
    std::cout << "3. Ask AI for implementation ideas\n";
    std::cout << "4. Write / generate code\n";
    std::cout << "5. Test the code\n";
    std::cout << "6. Review security and correctness\n";
    std::cout << "7. Improve the design\n";
    std::cout << "8. Deploy and monitor\n";
}

int main()
{
    const std::vector<FutureTask> aiTasks = {
        {
            "Demand forecasting and automatic restock recommendations",
            "AI-assisted",
            "AI could analyze sales history, inventory levels, seasonality, and supplier lead times to predict when products should be reordered."
        },
        {
            "Natural-language inventory search and automatic summaries",
            "AI-assisted",
            "Users could ask questions such as 'Which products are running low?' and receive a clear summary without learning special commands."
        },
        {
            "Automated testing, anomaly detection, and maintenance assistance",
            "AI-assisted",
            "AI could generate test cases, watch for unusual inventory behavior, and help developers investigate bugs or regressions faster."
        }
    };

    const std::vector<FutureTask> humanTasks = {
        {
            "Security, privacy, permissions, and approval of sensitive changes",
            "Human developer",
            "Access control and protection of business data require accountability, review, and careful judgment."
        },
        {
            "System architecture, business rules, and final verification",
            "Human developer",
            "Developers should decide what the system is allowed to do, verify AI-generated work, and remain responsible for correctness and product decisions."
        }
    };

    displayHeader();
    displayTasks("Three Tasks AI Could Help Automate", aiTasks);
    displayTasks("Two Tasks Human Developers Should Keep", humanTasks);
    displayWorkflow();

    return 0;
}
