#include "GameWorld.h"
#include "Map.h"
#include <utility>

GameWorld::GameWorld() : mapTree(), shaperTree() {}

void GameWorld::initializeGame(std::vector<Isle *> places, std::vector<RealmShaper *> players)
{
    shaperTree.initializeTree(std::move(players));
    mapTree.initializeMap(std::move(places));
}

Map& GameWorld::getMapTree()
{
    return mapTree;
}
ShaperTree& GameWorld::getShaperTree()
{
    return shaperTree;
}

bool GameWorld::hasAccess(RealmShaper *realmShaper, Isle *isle)
{
    bool hasAccess = false;

    if (!shaperTree.findPlayer(realmShaper->getName())) {
        return hasAccess;
    }

    int playerDepth = shaperTree.getDepth(realmShaper);
    int shaperTreeHeight = shaperTree.getDepth();
    int isleDepth = mapTree.getIsleDepth(isle);
    int totalMapDepth = mapTree.getDepth();
    int minAccessDepth = mapTree.calculateMinMapDepthAccess(playerDepth, shaperTreeHeight, totalMapDepth);

    return hasAccess = (isleDepth >= minAccessDepth);
}

void GameWorld::exploreArea(RealmShaper *realmShaper, Isle *isle)
{
    if (!hasAccess(realmShaper, isle))
    {
        // Player does not have access to the Isle
        std::cout << "[Explore Area] " << realmShaper->getName()
                  << " does not have access to explore area "
                  << isle->getName() << std::endl;
        return;
    }

    // Visit the Isle and interact with it
    std::cout << "[Explore Area] " << realmShaper->getName()
              << " visited " << isle->getName() << std::endl;

    // Collect item from the Isle
    realmShaper->collectItem(isle->getItem());

    // Display updated energy level
    std::cout << "[Energy] " << realmShaper->getName()
              << "'s new energy level is " << realmShaper->getEnergyLevel() << std::endl;

    // Set Isle's item to EMPTY after collection
    isle->setItem(EMPTY);
    // Check for overcrowding
    if (isle->increaseShaperCount())
    {
        // Isle is overcrowded and self-destructs
        std::cout << "[Overcrowding] " << isle->getName()
                  << " self-destructed, it will be removed from the map"
                  << std::endl;

        mapTree.remove(isle); // Remove the Isle from the map
    }
}

void GameWorld::craft(RealmShaper *realmShaper, const std::string &isleName)
{
    // Step 1: Check if the player has enough energy to craft
    if (!realmShaper->hasEnoughEnergy())
    {
        std::cout << "[Energy] " << realmShaper->getName()
                  << " does not have enough energy points: " << realmShaper->getEnergyLevel() << std::endl;
        return; // Exit the function as crafting is not possible
    }

    // Step 2: Log the crafting event
    std::cout << "[Energy] " << realmShaper->getName()
              << " has enough energy points: " << realmShaper->getEnergyLevel() << std::endl;
    // Step 3: Deduct the necessary energy for crafting
    realmShaper->loseEnergy();

    // Step 4: Create a new Isle
    Isle *newIsle = new Isle(isleName);

    // Step 5: Add the new Isle to the world map
    mapTree.insert(newIsle);
    std::cout << "[Craft] " << realmShaper->getName()
              << " crafted new Isle " << isleName << std::endl;
}


void GameWorld::displayGameState()
{
    // mapTree.displayMap();
    // shaperTree.displayTree();
}

void GameWorld::processGameEvents(const std::string &accessLogs, const std::string &duelLogs)
{
    std::ifstream accessLogStream(accessLogs);
    std::ifstream duelLogStream(duelLogs);

    // Skip header lines for both logs
    std::string skipLine;
    std::getline(accessLogStream, skipLine);
    std::getline(duelLogStream, skipLine);

    std::string accessLogEntry, duelLogEntry;
    int accessCount = 0;

    // Process access logs
    while (std::getline(accessLogStream, accessLogEntry)) {
        std::istringstream accessStream(accessLogEntry);
        std::string shaperName, isleName;

        accessStream >> shaperName >> isleName;
        RealmShaper *player = shaperTree.findPlayer(shaperName);

        if (!player) {
            continue; // Skip invalid player entries
        }

        Isle *targetIsle = mapTree.findIsle(isleName);

        if (targetIsle) {
            // Player explores the existing isle
            exploreArea(player, targetIsle);
        } else {
            // Player attempts to craft a new isle
            craft(player, isleName);
        }

        accessCount++;

        // Trigger duel processing every 5 access log entries
        if (accessCount % 5 == 0 && std::getline(duelLogStream, duelLogEntry)) {
            std::istringstream duelStream(duelLogEntry);
            std::string challengerName;
            bool duelResult;

            duelStream >> challengerName >> duelResult;

            RealmShaper *challenger = shaperTree.findPlayer(challengerName);
            if (challenger) {
                shaperTree.duel(challenger, duelResult);
            }

            displayGameState(); // Update game state after duels
        }
    }

    // Process remaining duels
    while (std::getline(duelLogStream, duelLogEntry)) {
        std::istringstream duelStream(duelLogEntry);
        std::string challengerName;
        bool duelResult;

        duelStream >> challengerName >> duelResult;

        RealmShaper *challenger = shaperTree.findPlayer(challengerName);
        if (challenger) {
            shaperTree.duel(challenger, duelResult);
            displayGameState(); // Update game state after remaining duels
        }
    }

    // Close the log files
    accessLogStream.close();
    duelLogStream.close();
}
void GameWorld::saveGameState(const std::string &currentIsles, const std::string &currentWorld, const std::string &currentShapers, const std::string &currentPlayerTree)
{
    mapTree.writeIslesToFile(currentIsles);
    mapTree.writeToFile(currentWorld);
    shaperTree.writeToFile(currentPlayerTree);
    shaperTree.writeShapersToFile(currentShapers);
}
