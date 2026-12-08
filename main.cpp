#include <iostream>
#include "GameFacade.h"
#include "Handlers.h"
#include "ConsoleUtils.h"

using namespace std;

int main() {
    setupConsoleUtf8();
    Base base(1000, 10, 50, 500, 1, 1);
    TerrainMap map(20, 15);

    for (int y = 0; y < 15; ++y) {
        for (int x = 0; x < 20; ++x) {
            if (x == 0 || y == 0 || x == 19 || y == 14) continue;
            int r = (x * 3 + y * 7) % 10;
            if (r < 3) map.setTerrain(x, y, make_unique<Forest>());
            else if (r < 5) map.setTerrain(x, y, make_unique<Swamp>());
            else if (r < 6) map.setTerrain(x, y, make_unique<Mountain>());
        }
    }
    GameFacade facade(base, map);

    CreateHandler createH;
    MoveHandler moveH;
    AttackHandler attackH;
    CollectHandler collectH;
    HealHandler healH;
    BuildHandler buildH;
    ResearchHandler researchH;
    DistributeHandler distributeH;
    ProduceHandler produceH;
    StatsHandler statsH;
    DrawHandler drawH;

    createH.setNext(&moveH);
    moveH.setNext(&attackH);
    attackH.setNext(&collectH);
    collectH.setNext(&healH);
    healH.setNext(&buildH);
    buildH.setNext(&researchH);
    researchH.setNext(&distributeH);
    distributeH.setNext(&produceH);
    produceH.setNext(&statsH);
    statsH.setNext(&drawH);

    facade.setHandlerChain(&createH);

    cout << "Введите 'help' для списка команд, 'exit' для выхода.\n\n";
    

    string input;

    while (true) {
        cout << "\n> ";
        getline(cin, input);

        if (input == "exit") break;
        if (input == "help") {
            cout << "  создать юнита <type> в <x>,<y>\n";
            cout << "   (Доступны следующие типы юнитов: Мечник(infantry), Лучник(archer), Конница(cavalry))\n";
            cout << "  переместить юнита <id> в <x>,<y>\n";
            cout << "  атаковать юнита <id> цель <id>\n";
            cout << "  собрать юнита <id> из <id>\n";
            cout << "  лечить юнита <id> цель <id>\n";
            cout << "  построить <type> в <x>,<y>\n";
            cout << "  исследовать <tech>\n";
            cout << "  распределить <amount> в <target>\n";
            cout << "  произвести <type> в <id>\n";
            cout << "  статистика\n";
            cout << "  карта\n";
            cout << "  exit\n";
            continue;
        }

        facade.processInput(input);
    }
    return 0;
}