//
//  ShopFacade.cpp
//  OOP4
//
//  Created by Анастасия Калегина on 19.12.2026.
//

#include "ShopFacade.h"
#include <sstream>
#include <iomanip>

std::string ShopFacade::logUserAction(const std::string& command) {
    if (loggerProxy_) loggerProxy_->log(LogEvent("INFO", "USER", command));
    return "user: " + command;
}

std::string ShopFacade::addProduct(const std::string& type, Price price, int qty, double weight) {
    int id = mediator_.createAndAddProduct(type, price, qty, weight);
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2)
        << "Товар создан и добавлен: ID=" << id << ", тип=" << type
        << ", цена=" << (price.getValue() / 100.0) << " руб., кол-во=" << qty
        << ", масса=" << weight << " кг.";
    return oss.str();
}

std::string ShopFacade::setProductPrice(int productId, Price newPrice) {
    mediator_.updateProductPrice(productId, newPrice);
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2)
        << "Цена товара ID=" << productId << " обновлена до " << (newPrice.getValue() / 100.0) << " руб.";
    return oss.str();
}

std::string ShopFacade::changeProductQuantity(int productId, int delta) {
    mediator_.changeProductQuantity(productId, delta);
    return "Остаток товара ID=" + std::to_string(productId) + " изменён на " + std::to_string(delta) + " шт.";
}

std::string ShopFacade::transferProduct(int productId, const std::string& fromWh, const std::string& toWh) {
    mediator_.transferProductBetweenWarehouses(productId, fromWh, toWh);
    return "Товар ID=" + std::to_string(productId) + " перенесён с '" + fromWh + "' на '" + toWh + "'.";
}

std::string ShopFacade::removeProduct(int productId) {
    mediator_.removeProduct(productId);
    return "Товар ID=" + std::to_string(productId) + " удалён.";
}

std::string ShopFacade::createOrder(const std::string& client,
                                    const std::vector<std::pair<int, int>>& itemsSpec,
                                    const std::string& deliveryType,
                                    const std::vector<std::string>& discountCodes) {
    int orderId = mediator_.createOrder(client, itemsSpec, deliveryType, discountCodes);
    Order* o = mediator_.getOrderManager().findById(orderId);
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2)
        << "Создан заказ #" << orderId << " для '" << client << "': " << *o;
    return oss.str();
}

std::string ShopFacade::confirmPayment(int orderId) {
    mediator_.confirmPayment(orderId);
    Order* o = mediator_.getOrderManager().findById(orderId);
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2)
        << "Оплата заказа #" << orderId << " подтверждена. Сумма: "
        << (o->getPaidAmount().getValue() / 100.0) << " руб.";
    return oss.str();
}

std::string ShopFacade::shipOrder(int orderId) {
    mediator_.shipOrder(orderId);
    return "Заказ #" + std::to_string(orderId) + " отправлен (SHIPPED).";
}

std::string ShopFacade::cancelOrder(int orderId) {
    mediator_.cancelOrder(orderId);
    return "Заказ #" + std::to_string(orderId) + " отменён (CANCELLED), резерв возвращён.";
}

std::string ShopFacade::showProducts() const { return mediator_.formatProductsReport(); }
std::string ShopFacade::showOrders() const { return mediator_.formatOrdersReport(); }
std::string ShopFacade::showStatistics() const { return mediator_.formatStatisticsReport(); }
std::string ShopFacade::showSettings() const { return mediator_.formatSettingsReport(); }

std::string ShopFacade::setLogger(const std::string& type, const std::string& filename) {
    if (!loggerProxy_) throw std::runtime_error("Прокси-логгер не инициализирован");
    loggerProxy_->setLoggerFromString(type, filename);
    return "Логгер переключён на: " + loggerProxy_->getCurrentLoggerName();
}

std::string ShopFacade::setFormat(const std::string& formatType) {
    if (!loggerProxy_) throw std::runtime_error("Прокси-логгер не инициализирован");
    loggerProxy_->setFormatterFromString(formatType);
    return "Формат логов переключён на: " + loggerProxy_->getCurrentFormatterName();
}

std::string ShopFacade::getHelp() const {
    return
        "=== ДОСТУПНЫЕ КОМАНДЫ (цены в рублях, вес в кг) ===\n"
        "  add product <type> <price_rub> <qty> <weight>\n"
        "  set price <id> <price_rub>\n"
        "  change qty <id> <delta>\n"
        "  transfer product <id> <from_wh> <to_wh>  (main/backup)\n"
        "  remove product <id>\n"
        "  create order <client> <id:qty,...> <courier|post|pickup> [discount10|...]\n"
        "  confirm payment <orderId>\n"
        "  ship order <orderId>\n"
        "  cancel order <orderId>\n"
        "  show products | show orders | show statistics | show settings | status\n"
        "  set_logger <console|file|null> [filename]\n"
        "  set_format <text|json|csv>\n"
        "  help | exit\n";
}
