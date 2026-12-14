#include "InventoryAgent.h"

#include <iomanip>
#include <iostream>
#include <limits>

InventoryAgent::InventoryAgent(InventorySystem& inventory)
    : inventory(inventory)
{
}

int InventoryAgent::chooseOrderQuantity(const Product& product) const
{
    int amount = product.getTargetStock() - product.getQuantity();
    return amount > 0 ? amount : 0;
}

AgentProposal InventoryAgent::createProposal(const Product& product) const
{
    AgentProposal proposal;
    proposal.sku = product.getSku();
    proposal.productName = product.getName();
    proposal.currentQuantity = product.getQuantity();
    proposal.recommendedOrderQuantity = chooseOrderQuantity(product);
    proposal.estimatedCost =
        proposal.recommendedOrderQuantity * product.getUnitPrice();
    proposal.reason =
        "Current quantity is at or below the configured reorder point.";
    proposal.requiresHumanApproval = true;
    return proposal;
}

void InventoryAgent::printAgentStep(int step, const std::string& text) const
{
    std::cout << "[Agent Step " << step << "] " << text << '\n';
}

void InventoryAgent::showDesign() const
{
    std::cout << "\n============================================================\n";
    std::cout << "              INVENTORY OPERATIONS AI AGENT\n";
    std::cout << "============================================================\n";
    std::cout << "Industry: Business / Inventory Operations\n\n";

    std::cout << "AGENT GOAL\n";
    std::cout << "  Monitor inventory and prepare safe restock proposals.\n\n";

    std::cout << "INFORMATION THE AGENT CAN ACCESS\n";
    std::cout << "  - SKU\n";
    std::cout << "  - Product name\n";
    std::cout << "  - Current quantity\n";
    std::cout << "  - Reorder point\n";
    std::cout << "  - Target stock level\n";
    std::cout << "  - Unit price\n\n";

    std::cout << "TOOLS THE AGENT CAN USE\n";
    std::cout << "  - Inventory lookup\n";
    std::cout << "  - Low-stock scanner\n";
    std::cout << "  - Restock quantity calculator\n";
    std::cout << "  - Estimated-cost calculator\n";
    std::cout << "  - Human approval prompt\n\n";

    std::cout << "ACTIONS THE AGENT CAN TAKE WITHOUT APPROVAL\n";
    std::cout << "  - Read inventory data\n";
    std::cout << "  - Identify low-stock Products\n";
    std::cout << "  - Calculate proposed reorder quantities\n";
    std::cout << "  - Estimate proposed purchase cost\n";
    std::cout << "  - Present a recommendation\n\n";

    std::cout << "ACTIONS THAT REQUIRE HUMAN APPROVAL\n";
    std::cout << "  - Place or simulate a purchase order\n";
    std::cout << "  - Change stored inventory quantities\n";
    std::cout << "  - Spend company money\n";
    std::cout << "  - Override inventory business rules\n\n";

    std::cout << "WHY HUMAN APPROVAL MATTERS\n";
    std::cout << "  The agent may recommend actions, but a human remains\n";
    std::cout << "  responsible for financial decisions and permanent data changes.\n";
}

void InventoryAgent::analyzeInventory() const
{
    const std::vector<const Product*> lowStock = inventory.getLowStockProducts();

    std::cout << "\n============================================================\n";
    std::cout << "                  AGENT INVENTORY ANALYSIS\n";
    std::cout << "============================================================\n";

    if (lowStock.empty())
    {
        std::cout << "No low-stock Products detected.\n";
        return;
    }

    for (const Product* product : lowStock)
    {
        AgentProposal proposal = createProposal(*product);

        std::cout << "\nSKU: " << proposal.sku << '\n';
        std::cout << "Product: " << proposal.productName << '\n';
        std::cout << "Current Quantity: " << proposal.currentQuantity << '\n';
        std::cout << "Recommended Order: "
                  << proposal.recommendedOrderQuantity << '\n';
        std::cout << "Estimated Cost: $" << std::fixed << std::setprecision(2)
                  << proposal.estimatedCost << '\n';
        std::cout << "Reason: " << proposal.reason << '\n';
        std::cout << "Human Approval Required: YES\n";
    }
}

void InventoryAgent::runGoal(const std::string& goal)
{
    std::cout << "\n============================================================\n";
    std::cout << "                    AI AGENT LOOP\n";
    std::cout << "============================================================\n";

    printAgentStep(1, "Receive goal: " + goal);
    printAgentStep(2, "Understand request: find low stock and prepare a restock proposal.");
    printAgentStep(3, "Check available data: inventory records and restock settings.");

    const std::vector<const Product*> lowStock = inventory.getLowStockProducts();

    if (lowStock.empty())
    {
        printAgentStep(4, "Choose tool: low-stock scanner.");
        printAgentStep(5, "Execute action: scan complete; no action is needed.");
        printAgentStep(6, "Check result: inventory levels are acceptable.");
        printAgentStep(7, "Goal complete.");
        return;
    }

    const Product& selected = *lowStock.front();
    AgentProposal proposal = createProposal(selected);

    printAgentStep(4,
        "Choose tool/action: restock calculator for SKU " +
        std::to_string(proposal.sku) + ".");

    printAgentStep(5,
        "Execute safe action: calculate a proposal without changing data.");

    std::cout << "\nPROPOSED ACTION\n";
    std::cout << "  Product: " << proposal.productName << '\n';
    std::cout << "  Current Quantity: " << proposal.currentQuantity << '\n';
    std::cout << "  Proposed Order Quantity: "
              << proposal.recommendedOrderQuantity << '\n';
    std::cout << "  Estimated Cost: $" << std::fixed << std::setprecision(2)
              << proposal.estimatedCost << '\n';

    printAgentStep(6,
        "Check result: proposal is valid, but it would spend money and change inventory.");

    printAgentStep(7,
        "Ask a human for approval before executing the purchase/order action.");

    std::cout << "\nApprove simulated restock for this Product? (y/n): ";
    char approval = 'n';
    std::cin >> approval;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (approval == 'y' || approval == 'Y')
    {
        Product* product = inventory.findBySku(proposal.sku);
        if (product != nullptr)
        {
            product->addStock(proposal.recommendedOrderQuantity);
            std::cout << "\nHUMAN APPROVAL RECEIVED.\n";
            std::cout << "Simulation completed: inventory quantity was updated.\n";
            std::cout << "No real purchase order was sent.\n";
        }
    }
    else
    {
        std::cout << "\nHuman did not approve the action. No inventory data changed.\n";
    }
}
