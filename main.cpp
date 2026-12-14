#include "Airport.h"

#include <functional>
#include <QtWidgets>

class Window : public QWidget {
    Airport airport;

    QStackedWidget* pages;
    QListWidget* nav;
    QLabel *stats, *historyDetail, *notice;

    QLineEdit *id, *airline, *search;
    QComboBox *type, *waiting, *assigned, *priority;

    QTableWidget *registry, *landing, *takeoff, *emergency, *history;
    QListWidget* logs;
    QVector<QLabel*> runwayLabels;

    QString s(const std::string& text) {
        return QString::fromStdString(text);
    }

    QVBoxLayout* page(QString title, QString subtitle) {
        auto* widget = new QWidget;
        auto* layout = new QVBoxLayout(widget);
        layout->setContentsMargins(30, 22, 30, 22);

        auto* heading = new QLabel(title);
        heading->setObjectName("heading");
        layout->addWidget(heading);

        auto* description = new QLabel(subtitle);
        description->setWordWrap(true);
        layout->addWidget(description);

        pages->addWidget(widget);
        return layout;
    }

    QPushButton* button(QString label, QLayout* layout,
                        std::function<void()> action) {
        auto* b = new QPushButton(label);
        layout->addWidget(b);

        connect(b, &QPushButton::clicked, this, [this, action] {
            try {
                action();
                notice->setText("Operation successful");
                refresh();
            } catch (const std::exception& e) {
                notice->setText(s(e.what()));
                QMessageBox::warning(
                    this, "Airport control", s(e.what()));
            }
        });

        return b;
    }

    QTableWidget* table(QVBoxLayout* layout) {
        auto* t = new QTableWidget(0, 6);
        t->setHorizontalHeaderLabels({
            "Flight ID", "Airline", "Operation",
            "Status", "Runway", "Emergency"
        });
        t->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        t->setEditTriggers(QAbstractItemView::NoEditTriggers);
        t->setSelectionBehavior(QAbstractItemView::SelectRows);
        t->setAlternatingRowColors(true);
        layout->addWidget(t);
        return t;
    }

    void fill(QTableWidget* t, const std::vector<Flight*>& flights) {
        t->setRowCount(static_cast<int>(flights.size()));

        int rowIndex = 0;
        for (auto* flight : flights) {
            QStringList row {
                s(flight->id),
                s(flight->airline),
                s(flight->type),
                s(flight->status),
                s(flight->runway),
                flight->emergency ? "YES" : "No"
            };

            for (int column = 0; column < 6; ++column) {
                t->setItem(rowIndex, column,
                           new QTableWidgetItem(row[column]));
            }
            ++rowIndex;
        }
    }

    void refresh() {
        auto allFlights = airport.flights.all();

        const QString oldWaiting = waiting->currentText();
        const QString oldAssignedId =
            assigned->currentData().toString();

        waiting->clear();
        assigned->clear();

        int waitingCount = 0;
        int assignedCount = 0;
        int completedCount = 0;

        for (auto* flight : allFlights) {
            if (flight->status == "Waiting") {
                ++waitingCount;
                waiting->addItem(s(flight->id));
            }

            if (flight->status == "Assigned") {
                ++assignedCount;

                const QString flightId = s(flight->id);
                const QString displayText =
                    flightId + " — " +
                    s(flight->airline) + " — " +
                    s(flight->type).toUpper() + " — " +
                    s(flight->runway);

                // Show flight details, but keep the ID as the item data.
                assigned->addItem(displayText, QVariant(flightId));
            }

            if (flight->status == "Completed") {
                ++completedCount;
            }
        }

        waiting->setCurrentIndex(
            qMax(0, waiting->findText(oldWaiting)));

        assigned->setCurrentIndex(
            qMax(0, assigned->findData(QVariant(oldAssignedId))));

        stats->setText(
            QString("TOTAL FLIGHTS   %1     |     WAITING   %2"
                    "     |     ACTIVE   %3     |     COMPLETED   %4"
                    "     |     EMERGENCY   %5")
                .arg(static_cast<int>(allFlights.size()))
                .arg(waitingCount)
                .arg(assignedCount)
                .arg(completedCount)
                .arg(static_cast<int>(airport.emergency.all().size())));

        int runwayIndex = 0;
        for (auto* runway : airport.runways.all()) {
            auto* label = runwayLabels[runwayIndex++];

            label->setText(
                s(runway->name) + "\n" +
                (runway->flight
                     ? "OCCUPIED · " + s(runway->flight->id)
                     : QString("AVAILABLE")));

            label->setStyleSheet(
                runway->flight
                    ? "background:#463324;color:#ffce83;"
                      "padding:22px;border-radius:9px;"
                    : "background:#123f3d;color:#80efcf;"
                      "padding:22px;border-radius:9px;");
        }

        std::vector<Flight*> filteredFlights;

        if (search->text().trimmed().isEmpty()) {
            filteredFlights = allFlights;
        } else if (auto* found = airport.flights.find(
                       search->text().trimmed().toUpper()
                           .toStdString())) {
            filteredFlights.push_back(found);
        }

        fill(registry, filteredFlights);
        fill(landing, airport.landing.all());
        fill(takeoff, airport.takeoff.all());
        fill(emergency, airport.emergency.all());

        auto records = airport.history.all();
        std::vector<Flight*> historyFlights;
        for (auto& flight : records) {
            historyFlights.push_back(&flight);
        }
        fill(history, historyFlights);

        auto* selected = airport.history.selected();
        historyDetail->setText(
            selected
                ? s(selected->id + " | " + selected->airline + " | " +
                    selected->type + " | " + selected->runway)
                : "NO COMPLETED FLIGHTS YET.");

        logs->clear();
        for (const auto& operation : airport.operations.all()) {
            logs->addItem(s(operation));
        }
    }

public:
    Window() {
        setWindowTitle("AeroControl | Airport Runway Control Simulator");
        resize(1250, 780);

        auto* root = new QHBoxLayout(this);
        root->setContentsMargins(0, 0, 0, 0);

        auto* sidebar = new QWidget;
        sidebar->setObjectName("sidebar");
        sidebar->setFixedWidth(225);

        auto* sidebarLayout = new QVBoxLayout(sidebar);

        auto* brand = new QLabel("AERO / CONTROL");
        brand->setObjectName("heading");
        sidebarLayout->addWidget(brand);

        nav = new QListWidget;
        nav->addItems({
            "01  Overview",
            "02  Flight registry",
            "03  Waiting queues",
            "04  Emergency control",
            "05  Runway operations",
            "06  Flight history",
            "07  Recent operations"
        });
        sidebarLayout->addWidget(nav);
        root->addWidget(sidebar);

        auto* mainLayout = new QVBoxLayout;
        root->addLayout(mainLayout, 1);

        pages = new QStackedWidget;
        mainLayout->addWidget(pages, 1);

        notice = new QLabel("Ready");
        notice->setStyleSheet("padding:12px;color:#8ed9f8;");
        mainLayout->addWidget(notice);

        auto* layout = page(
            "Air traffic overview",
            "Current airport operations");

        stats = new QLabel;
        stats->setWordWrap(true);
        stats->setStyleSheet(
            "background:#182e48;padding:22px;border-radius:10px;"
            "color:#a8ddff;font-weight:bold;");
        layout->addWidget(stats);

        auto* runwayLayout = new QHBoxLayout;
        layout->addLayout(runwayLayout);

        for (int i = 0; i < 3; ++i) {
            auto* runwayLabel = new QLabel;
            runwayLabel->setAlignment(Qt::AlignCenter);
            runwayLabel->setMinimumHeight(110);
            runwayLabels.append(runwayLabel);
            runwayLayout->addWidget(runwayLabel);
        }

        layout->addStretch();

        layout = page(
            "Flight registry",
            "Register a flight or search by Flight ID.");

        auto* form = new QFormLayout;
        id = new QLineEdit;
        airline = new QLineEdit;
        type = new QComboBox;
        type->addItems({"Landing", "Takeoff"});

        form->addRow("Flight ID", id);
        form->addRow("Airline", airline);
        form->addRow("Operation", type);
        layout->addLayout(form);

        button("Add flight / request operation", layout, [this] {
            airport.add(
                id->text().trimmed().toUpper().toStdString(),
                airline->text().trimmed().toStdString(),
                type->currentText().toStdString());

            id->clear();
            airline->clear();
        });

        search = new QLineEdit;
        search->setPlaceholderText("Search by Flight ID");
        layout->addWidget(search);

        registry = table(layout);
        connect(search, &QLineEdit::textChanged, this, [this] {
            refresh();
        });

        layout = page(
            "FLIGHT QUEUES",
            "FLIGHTS AWAITING RUNWAY ASSIGNMENT.");

        layout->addWidget(new QLabel("ARRIVALS AWAITING LANDING"));
        landing = table(layout);

        layout->addWidget(new QLabel("DEPARTURES AWAITING TAKEOFF"));
        takeoff = table(layout);

        layout = page(
            "EMERGENCY PRIORITY MANAGEMENT",
            "Set or update the priority of a waiting flight. "
            "Priority 3 is the highest.");

        waiting = new QComboBox;
        priority = new QComboBox;
        priority->addItems({
            "1 - Elevated",
            "2 - Urgent",
            "3 - Critical"
        });

        layout->addWidget(new QLabel("FLIGHT"));
        layout->addWidget(waiting);

        layout->addWidget(new QLabel("PRIORITY LEVEL"));
        layout->addWidget(priority);

        button("SET EMERGENCY PRIORITY", layout, [this] {
            airport.declareEmergency(
                waiting->currentText().toStdString(),
                priority->currentIndex() + 1);
        });

        button("CANCEL WAITING FLIGHT", layout, [this] {
            airport.cancel(waiting->currentText().toStdString());
        });

        layout->addWidget(new QLabel("EMERGENCY FLIGHTS"));
        emergency = table(layout);

        layout = page(
            "RUNWAY OPERATIONS",
            "ASSIGN A WAITING FLIGHT TO AN AVAILABLE RUNWAY.");

        button("ASSIGN NEXT AVAILABLE RUNWAY", layout, [this] {
            airport.assign();
        });

        layout->addWidget(new QLabel("FLIGHT TO COMPLETE"));

        assigned = new QComboBox;
        layout->addWidget(assigned);

        button("COMPLETE SELECTED FLIGHT", layout, [this] {
            const QString flightId =
                assigned->currentData().toString();

            airport.complete(flightId.toStdString());
        });

        layout->addStretch();

        layout = page(
            "FLIGHT HISTORY",
            "REVIEW COMPLETED FLIGHT OPERATIONS.");

        historyDetail = new QLabel;
        historyDetail->setWordWrap(true);
        layout->addWidget(historyDetail);

        auto* historyControls = new QHBoxLayout;
        layout->addLayout(historyControls);

        button("PREVIOUS FLIGHT", historyControls, [this] {
            airport.history.previous();
        });

        button("NEXT FLIGHT", historyControls, [this] {
            airport.history.next();
        });

        history = table(layout);

        layout = page(
            "RECENT OPERATIONS",
            "LATEST OPERATIONS ARE LISTED FIRST.");

        logs = new QListWidget;
        layout->addWidget(logs);

        connect(nav, &QListWidget::currentRowChanged,
                pages, &QStackedWidget::setCurrentIndex);
        nav->setCurrentRow(0);

        setStyleSheet(
            "QWidget{background:#0d192b;color:#e0eaf5;"
            "font-family:Segoe UI;font-size:14px;}"
            "QWidget#sidebar{background:#12253b;}"
            "QLabel#heading{font-size:25px;font-weight:bold;"
            "color:#f1f7ff;}"
            "QPushButton{background:#1675a9;color:white;border:0;"
            "border-radius:6px;padding:11px;font-weight:bold;}"
            "QPushButton:hover{background:#208fc5;}"
            "QLineEdit,QComboBox{background:#172b43;"
            "border:1px solid #35516b;border-radius:5px;padding:8px;}"
            "QListWidget,QTableWidget{background:#14253a;"
            "alternate-background-color:#192e46;"
            "border:1px solid #29435d;gridline-color:#29435d;}"
            "QListWidget::item{padding:10px;}"
            "QListWidget::item:selected{background:#22648c;}"
            "QHeaderView::section{background:#203b56;color:#c9e8ff;"
            "padding:8px;border:0;}"
            "QTableWidget::item:selected{background:#22648c;}");

        refresh();
    }
};

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    Window window;
    window.show();
    return app.exec();
}