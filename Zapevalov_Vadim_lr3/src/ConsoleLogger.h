//
// Created by MECHREVO on 08.11.2026.
//

#ifndef OOP_LAB_CONSOLELOGGER_H
#define OOP_LAB_CONSOLELOGGER_H

#include <iosfwd>
#include <string>
#include "Observer.h"

// Наблюдатель, который превращает события в вывод
class ConsoleLogger : public Observer {
public:
    explicit ConsoleLogger(std::ostream& output);
    void onEvent(const Event& event) override;
private:
    std::string factionName(Faction faction) const;
    std::ostream& output_;
};


#endif //OOP_LAB_CONSOLELOGGER_H
