//
//  Commands.cpp
//  OOP4
//
//  Created by Анастасия Калегина on 19.12.2026.
//

#include "Commands.h"

std::string AddProductCommand::execute(ShopFacade& f) { return f.addProduct(type_, price_, qty_, weight_); }
std::string SetPriceCommand::execute(ShopFacade& f) { return f.setProductPrice(productId_, newPrice_); }
std::string ChangeQuantityCommand::execute(ShopFacade& f) { return f.changeProductQuantity(productId_, delta_); }
std::string TransferProductCommand::execute(ShopFacade& f) { return f.transferProduct(productId_, fromWh_, toWh_); }
std::string RemoveProductCommand::execute(ShopFacade& f) { return f.removeProduct(productId_); }
std::string CreateOrderCommand::execute(ShopFacade& f) { return f.createOrder(client_, items_, deliveryType_, discounts_); }
std::string ConfirmPaymentCommand::execute(ShopFacade& f) { return f.confirmPayment(orderId_); }
std::string ShipOrderCommand::execute(ShopFacade& f) { return f.shipOrder(orderId_); }
std::string CancelOrderCommand::execute(ShopFacade& f) { return f.cancelOrder(orderId_); }
std::string ShowProductsCommand::execute(ShopFacade& f) { return f.showProducts(); }
std::string ShowOrdersCommand::execute(ShopFacade& f) { return f.showOrders(); }
std::string ShowStatisticsCommand::execute(ShopFacade& f) { return f.showStatistics(); }
std::string ShowSettingsCommand::execute(ShopFacade& f) { return f.showSettings(); }
std::string HelpCommand::execute(ShopFacade& f) { return f.getHelp(); }

std::string SetLoggerCommand::execute(ShopFacade& f) { return f.setLogger(type_, filename_); }
std::string SetFormatCommand::execute(ShopFacade& f) { return f.setFormat(format_); }
