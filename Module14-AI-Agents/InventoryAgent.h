#ifndef INVENTORYAGENT_H
#define INVENTORYAGENT_H

#include <string>
#include "InventorySystem.h"

struct AgentProposal
{
    int sku = 0;
    std::string productName;
    int currentQuantity = 0;
    int recommendedOrderQuantity = 0;
    double estimatedCost = 0.0;
    std::string reason;
    bool requiresHumanApproval = true;
};

class InventoryAgent
{
private:
    InventorySystem& inventory;

    int chooseOrderQuantity(const Product& product) const;
    AgentProposal createProposal(const Product& product) const;
    void printAgentStep(int step, const std::string& text) const;

public:
    explicit InventoryAgent(InventorySystem& inventory);

    void showDesign() const;
    void analyzeInventory() const;
    void runGoal(const std::string& goal);
};

#endif
