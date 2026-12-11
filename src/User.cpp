#include "User.h"

User::User(const QString& usernameValue, const QString& passwordValue)
    : username(usernameValue), password(passwordValue) {}

QString User::getUsername() const { return username; }
bool User::checkPassword(const QString& value) const { return password == value; }

Admin::Admin(const QString& username, const QString& password) : User(username, password) {}
QString Admin::getRole() const { return "Admin"; }
bool Admin::canManageInventory() const { return true; }
bool Admin::canViewReports() const { return true; }

Cashier::Cashier(const QString& username, const QString& password) : User(username, password) {}
QString Cashier::getRole() const { return "Cashier"; }
bool Cashier::canManageInventory() const { return false; }
bool Cashier::canViewReports() const { return false; }
