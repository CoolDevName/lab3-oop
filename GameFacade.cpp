#include "GameFacade.h"
#include "Handlers.h"
#include <iostream>

using namespace std;

void GameFacade::processInput(const string& input) {
    if (firstHandler) {
        if (!firstHandler->handle(input, *this)) {
            cout << "Ошибка! Неизвестная команда или неверные аргументы.\n";
        }
    }
    if (input != "карта") {
        drawMap();
    }
}

void GameFacade::createUnit(const string& type, int x, int y) {
    if (type == "infantry") mediator.base.createUnit(infFactory, "swordsman", x, y);
    else if (type == "archer") mediator.base.createUnit(arcFactory, "light", x, y);
    else if (type == "cavalry") mediator.base.createUnit(cavFactory, "cataphract", x, y);
    else cout << "Ошибка! Неизвестный тип юнита.\n";
}

void GameFacade::moveUnit(int id, int x, int y) {
    Unit* u = mediator.base.findUnitById(id);
    if (!u) { cout << "Ошибка! Юнит не найден.\n"; return; }
    Terrain* t = mediator.map.getTerrain(x, y);
    u->move(x - u->x(), y - u->y(), mediator.map.getWidth(), mediator.map.getHeight(), t);
}

void GameFacade::attackUnit(int attackerId, int targetId) {
    Unit* a = mediator.base.findUnitById(attackerId);
    Unit* t = mediator.base.findUnitById(targetId);
    if (!a || !t) { cout << "Ошибка! Юнит не найден.\n"; return; }
    a->attackUnit(*t);
}

void GameFacade::collectResource(int unitId, int resId) {
    cout << "Юнит " << unitId << " собирает ресурсы из объекта " << resId << "\n";
    mediator.base.addResources(50);
}

void GameFacade::healUnit(int unitId, int targetId) {
    Unit* u = mediator.base.findUnitById(unitId);
    Unit* t = mediator.base.findUnitById(targetId);
    if (u && t) {
        t->heal(20);
        cout << "Юнит " << unitId << " вылечил юнита " << targetId << " на 20 HP\n";
    }
    else cout << "Ошибка! Юнит не найден.\n";
}

void GameFacade::buildBuilding(const string& type, int x, int y) {
    mediator.buildBuilding(type, x, y);
}

void GameFacade::research(const string& tech) {
    if (mediator.base.spendResources(100)) {
        cout << "Исследование " << tech << " завершено!\n";
    }
}

void GameFacade::distributeResources(int amount, const string& target) {
    if (mediator.base.spendResources(amount)) {
        cout << "Ресурсы (" << amount << ") переданы в " << target << "\n";
    }
}

void GameFacade::produceUnit(const string& type, int buildingId) {
    cout << "В здании " << buildingId << " начато производство: " << type << "\n";
    createUnit(type, 1, 1);
}
void GameFacade::drawMap() {
    mediator.map.draw(mediator.base, mediator.buildings);
}
void GameFacade::getStats() {
    cout << "Статистика\n";
    cout << "  Юнитов на базе: " << mediator.base.getCurrentUnits() << "\n";
    cout << "  Ресурсов: " << mediator.base.getResources() << "\n";
    cout << "  Зданий: " << mediator.buildings.size() << "\n";
    cout << "Список Юнитов\n";
    for (int i = 0; i < mediator.base.getCurrentUnits(); ++i) {
        Unit* u = mediator.base.getUnit(i);
        if (u) {
            cout << "ID: " << u->getId() << " - " << u->name() << " (x=" << u->x() << ",y=" << u->y() << ")\n";
        }
    }
}