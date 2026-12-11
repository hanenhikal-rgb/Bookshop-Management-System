#ifndef USER_H
#define USER_H

#include <QString>

class User {
private:
    QString username;
    QString password;

public:
    User(const QString& username, const QString& password);
    virtual ~User() = default;

    QString getUsername() const;
    bool checkPassword(const QString& value) const;
    virtual QString getRole() const = 0;
    virtual bool canManageInventory() const = 0;
    virtual bool canViewReports() const = 0;
};

class Admin : public User {
public:
    Admin(const QString& username, const QString& password);
    QString getRole() const override;
    bool canManageInventory() const override;
    bool canViewReports() const override;
};

class Cashier : public User {
public:
    Cashier(const QString& username, const QString& password);
    QString getRole() const override;
    bool canManageInventory() const override;
    bool canViewReports() const override;
};

#endif
