//
//  Order.cpp
//  OOP4
//
//  Created by Анастасия Калегина on 19.12.2026.
//

#include "Order.h"
#include <stdexcept>
#include <sstream>

void Order::addItem(int sourceProductId, std::unique_ptr<Product> prodSnapshot, int qty) {
    if (status_ != OrderStatus::PENDING) {
        throw std::runtime_error("Нельзя менять состав заказа после оплаты или отмены");
    }
    items_.push_back(std::make_unique<OrderItem>(sourceProductId, std::move(prodSnapshot), qty));
    recalculate();
}

void Order::addGift(std::unique_ptr<Product> gift) {
    if (!hasGift_) {
        items_.push_back(std::make_unique<OrderItem>(-1, std::move(gift), 1));
        hasGift_ = true;
    }
}

void Order::applyDiscount(std::unique_ptr<DiscountStrategy> discount) {
    if (status_ != OrderStatus::PENDING) {
        throw std::runtime_error("Нельзя применить акцию к заказу не в статусе PENDING");
    }
    discounts_.push_back(std::move(discount));
    recalculate();
}

void Order::setDelivery(std::unique_ptr<Delivery> delivery) {
    if (status_ != OrderStatus::PENDING) {
        throw std::runtime_error("Нельзя изменить доставку после оплаты или отмены");
    }
    delivery_ = std::move(delivery);
    recalculate();
}

void Order::removeObserver(OrderObserver* obs) {
    observers_.erase(std::remove(observers_.begin(), observers_.end(), obs), observers_.end());
}

void Order::setStatus(OrderStatus newStatus) {
    if (status_ == newStatus) return; // идемпотентно: без повторного лога/события

    bool valid = false;
    if (status_ == OrderStatus::PENDING && (newStatus == OrderStatus::PAID || newStatus == OrderStatus::CANCELLED)) valid = true;
    else if (status_ == OrderStatus::PAID && (newStatus == OrderStatus::SHIPPED || newStatus == OrderStatus::CANCELLED)) valid = true;
    else if (status_ == OrderStatus::SHIPPED && newStatus == OrderStatus::DELIVERED) valid = true;

    if (!valid) {
        throw std::runtime_error("Недопустимый переход статуса: " + statusToString(status_) + " -> " + statusToString(newStatus));
    }

    OrderStatus old = status_;
    if (newStatus == OrderStatus::PAID && !isPaid_) {
        recalculate();
        paidAmount_ = Price(totalGoodsPrice_.getValue() + deliveryCost_.getValue());
        isPaid_ = true;
    }
    if (newStatus == OrderStatus::CANCELLED && isPaid_) {
        paidAmount_ = Price(0);
    }

    status_ = newStatus;

    if (logger_) {
        std::ostringstream oss;
        oss << "order #" << id_ << ": status changed to " << statusToString(newStatus)
            << " (" << *this << ")";
        logger_->log(LogEvent("INFO", "ORDER", oss.str()));
    }

    for (auto obs : observers_) {
        obs->onStatusChanged(id_, old, newStatus);
    }
}

void Order::recalculate() {
    if (isPaid_) return;

    std::int64_t goodsSum = 0;
    for (const auto& item : items_) {
        goodsSum += item->getTotalPrice();
    }
    totalGoodsPrice_ = Price(goodsSum);
    cashback_ = Price(0);

    if (delivery_) {
        if (!delivery_->isAvailable(*this)) {
            throw std::runtime_error("Доставка недоступна для текущего веса заказа #" + std::to_string(id_));
        }
        deliveryCost_ = delivery_->getCost(*this);
    } else {
        deliveryCost_ = Price(0);
    }

    for (const auto& d : discounts_) {
        d->apply(*this);
    }
}

double Order::getTotalWeight() const {
    double w = 0.0;
    for (const auto& item : items_) {
        w += item->getTotalWeight();
    }
    return w;
}
