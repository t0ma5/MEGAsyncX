#ifndef ACCOUNT_SWITCHER_WIDGET_H
#define ACCOUNT_SWITCHER_WIDGET_H

#include <QDialog>
#include <QStringList>
#include <QWidget>

class MegaApplication;
class QCheckBox;
class QLabel;
class QLineEdit;
class QListWidgetItem;
class QListWidget;
class QPushButton;

class AccountSwitcherWidget : public QWidget
{
    Q_OBJECT

public:
    explicit AccountSwitcherWidget(MegaApplication* app, QWidget* parent = nullptr);

protected:
    void showEvent(QShowEvent* event) override;

private slots:
    void refresh();
    void onSwitch();
    void onAdd();
    void onRemove();
    void onRemoveAllInactive();
    void onItemDoubleClicked(QListWidgetItem* item);
    void onContextMenu(const QPoint& position);
    void updateButtons();
    void onImport();
    void onExport();
    void onForgetAll();

private:
    QString selectedEmail() const;
    QStringList selectedEmails() const;
    void removeAccounts(const QStringList& emails);
    // Brings the active account into view, or the one to return to while signed out.
    void scrollToActive();

    MegaApplication* mApp;
    QLabel* mHeading;
    QLineEdit* mFilter;
    QListWidget* mList;
    QPushButton* mSwitchButton;
    QPushButton* mAddButton;
    QPushButton* mRemoveButton;
    QPushButton* mRemoveAllButton;
    QPushButton* mImportButton;
    QPushButton* mExportButton;
    QPushButton* mForgetAllButton;
    QCheckBox* mConfirmSwitch;
    QCheckBox* mOpenFiles;
    QCheckBox* mSortByFreeSpace;
};

// The account list in its own window, for when Settings has no Account tab to offer.
class AccountSwitcherDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AccountSwitcherDialog(MegaApplication* app, QWidget* parent = nullptr);
};

#endif
