//
//  main.cpp
//  OOP4
//
//  Created by Анастасия Калегина on 19.12.2026.
//
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <clocale>
#include "OrderMediator.h"
#include "ShopFacade.h"
#include "CommandParserChain.h"
#include "Logging.h"

static void executeLine(CommandHandler& chain, ShopFacade& facade,
                        const std::string& line, bool logUser = true) {
    std::cout << "\n> " << line << std::endl;
    try {
        if (logUser) facade.logUserAction(line);
        auto cmd = chain.handle(line);
        if (cmd) {
            std::string result = cmd->execute(facade);
            std::cout << result << std::endl;
        }
    } catch (const std::exception& e) {
        if (auto lp = facade.getLoggerProxy()) {
            ErrorHandler::reportError(*lp, e.what());
        }
        std::cout << "[ОШИБКА] " << e.what() << std::endl;
    }
}

static void runDemoScenarios() {
    std::cout << "=== ДЕМОНСТРАЦИОННЫЕ СЦЕНАРИИ ЛР4 ===\n";

    OrderMediator mediator(50, 20);
    auto loggerProxy = std::make_shared<LoggingProxy>();
    ShopFacade facade(mediator, loggerProxy);
    auto chain = buildDefaultCommandChain();

    // --- Сценарий 1: консоль + текстовый формат ---
    std::cout << "\n--- СЦЕНАРИЙ 1: Консоль + текстовый формат ---\n";
    executeLine(*chain, facade, "set_logger console");
    executeLine(*chain, facade, "set_format text");
    executeLine(*chain, facade, "add product smartphone 500.00 3 0.2");
    executeLine(*chain, facade, "add product milk 1.50 10 1.0");
    executeLine(*chain, facade, "create order \"Иван\" 1:1,2:2 courier discount10");
    executeLine(*chain, facade, "confirm payment 1");

    // --- Сценарий 2: файл + JSON, изменение цены ---
    std::cout << "\n--- СЦЕНАРИЙ 2: Файл logs.json + JSON ---\n";
    executeLine(*chain, facade, "set_logger file logs.json");
    executeLine(*chain, facade, "set_format json");
    executeLine(*chain, facade, "set price 1 850.00");
    std::cout << "(Логи пишутся в файл logs.json в JSON-формате)\n";

    // --- Сценарий 3: ошибка и отключение логирования ---
    std::cout << "\n--- СЦЕНАРИЙ 3: Ошибка, NullLogger, повторное включение ---\n";
    executeLine(*chain, facade, "set_logger console");
    executeLine(*chain, facade, "set_format text");
    executeLine(*chain, facade, "ship order 2"); // заказа 2 нет или не оплачен -> ERROR
    executeLine(*chain, facade, "set_logger null");
    executeLine(*chain, facade, "cancel order 2"); // логи не пишутся
    executeLine(*chain, facade, "set_logger console");
    executeLine(*chain, facade, "status");

    // --- Сценарий 4: переключение форматов на лету ---
    std::cout << "\n--- СЦЕНАРИЙ 4: CSV / text на лету ---\n";
    executeLine(*chain, facade, "set_format csv");
    executeLine(*chain, facade, "show warehouse");
    executeLine(*chain, facade, "set_format text");
    executeLine(*chain, facade, "show warehouse");

    // --- Проверка исправлений ЛР2–3 ---
    std::cout << "\n--- ПРОВЕРКА ИСПРАВЛЕНИЙ ---\n";
    executeLine(*chain, facade, "create order \"Петр\" 2:25 post"); // 25 кг, post до 10 кг -> отказ
    executeLine(*chain, facade, "show products"); // резерв не должен остаться

    // DeliveryProxy::forceUnavailable
    DeliveryProxy proxy(std::make_unique<CourierDelivery>());
    proxy.setForceUnavailable(true);
    Order test(99, "Тест");
    test.addItem(1, std::make_unique<Milk>(150, 1, 1.0), 1);
    bool ok = proxy.isAvailable(test);
    std::cout << "[PROXY forceUnavailable] isAvailable = " << (ok ? "true" : "false")
              << " (ожидается false)\n";

    // Подарок не меняет вес
    std::cout << "[GIFT] До подарка вес: " << test.getTotalWeight() << " кг";
    test.addGift(std::make_unique<Milk>(0, 1, 0.0));
    std::cout << ", после подарка: " << test.getTotalWeight() << " кг (ожидается без изменений)\n";
}

int main() {
    if (!std::setlocale(LC_ALL, "ru_RU.UTF-8")) {
        std::setlocale(LC_ALL, "");
    }

    runDemoScenarios();

    OrderMediator interactiveMediator(50, 20);
    auto interactiveLogger = std::make_shared<LoggingProxy>();
    ShopFacade interactiveFacade(interactiveMediator, interactiveLogger);
    auto chain = buildDefaultCommandChain();

    std::cout << "\n=== ИНТЕРАКТИВНЫЙ РЕЖИМ (help — список команд, exit — выход) ===\n";
    std::string input;
    while (true) {
        std::cout << "\nshop> ";
        if (!std::getline(std::cin, input)) break;
        if (input == "exit" || input == "quit") {
            std::cout << "Выход из программы.\n";
            break;
        }
        if (input.empty()) continue;

        try {
            interactiveFacade.logUserAction(input);
            auto cmd = chain->handle(input);
            if (cmd) {
                std::cout << cmd->execute(interactiveFacade) << std::endl;
            }
        } catch (const std::exception& e) {
            ErrorHandler::reportError(*interactiveLogger, e.what());
            std::cout << "[ОШИБКА] " << e.what() << std::endl;
        }
    }

    return 0;
}
