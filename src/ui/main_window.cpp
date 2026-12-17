#include "main_window.h"
#include "../model/storage.h"

#include <FL/Fl_Box.H>
#include <FL/Fl_Group.H>
#include <FL/fl_ask.H>

#include <sstream>
#include <algorithm>
#include <filesystem>
#include <utility>
#include <string>
#include <vector>

namespace delivery {
namespace {

/** @brief Creates a left-aligned bold label. @param x Horizontal position. @param y Vertical position. @param w Label width. @param text Text shown in the label. */
void addSectionLabel(int x, int y, int w, const char* text) {
    Fl_Box* label = new Fl_Box(x, y, w, 22, text);
    label->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
    label->labelfont(FL_BOLD);
}

/** @brief Converts user-entered text to a single browser row.
 * FLTK browsers interpret line breaks as separate rows, so multiline order
 * contents must be flattened before being passed to Fl_Browser::add().
 */
std::string singleLine(std::string value) {
    std::string result;
    result.reserve(value.size());
    bool previousSpace = false;
    for (unsigned char ch : value) {
        if (ch == '\\r' || ch == '\\n' || ch == '\\t' || ch < 0x20) {
            if (!previousSpace && !result.empty()) result.push_back(' ');
            previousSpace = true;
        } else {
            result.push_back(static_cast<char>(ch));
            previousSpace = (ch == ' ');
        }
    }
    while (!result.empty() && result.back() == ' ') result.pop_back();
    return result;
}

/** @brief Makes a display line with order data and courier ID. @param order Order to show. @return Formatted text for the browser. */
std::string orderLine(const Order& order) {
    std::ostringstream stream;
    stream << "#" << order.getId() << "  |  " << singleLine(order.getCustomerName())
           << "  |  " << singleLine(order.getAddress()) << "  |  " << singleLine(order.getContents())
           << "  |  " << statusToString(order.getStatus());

    if (order.getCourierId() >= 0) {
        stream << "  |  courier #" << order.getCourierId();
    }

    return stream.str();
}

/** @brief Collects IDs of orders waiting without a courier. @param system System to check. @return IDs of orders that can be assigned. */
std::vector<int> assignableOrderIds(const DeliverySystem& system) {
    std::vector<int> ids;

    for (const Order& order : system.getOrders()) {
        if (order.getStatus() == OrderStatus::WaitingForCourier &&
            order.getCourierId() == -1) {
            ids.push_back(order.getId());
        }
    }

    return ids;
}

/** @brief Collects IDs of couriers that can take an order. @param system System to check. @return IDs of available couriers. */
std::vector<int> availableCourierIds(const DeliverySystem& system) {
    std::vector<int> ids;

    for (const auto& courier : system.getCouriers()) {
        if (courier && system.isCourierAvailable(courier->getId())) {
            ids.push_back(courier->getId());
        }
    }

    return ids;
}

/** @brief Collects IDs of assigned orders that are not delivered. @param system System to check. @return IDs of active assigned orders. */
std::vector<int> activeOrderIds(const DeliverySystem& system) {
    std::vector<int> ids;

    for (const Order& order : system.getOrders()) {
        if (order.getStatus() != OrderStatus::Delivered &&
            order.getCourierId() >= 0) {
            ids.push_back(order.getId());
        }
    }

    return ids;
}

/** @brief Finds an order for the interface. @param system System to search. @param id Order ID. @return Pointer to the order, or nullptr if missing. */
const Order* findOrderById(const DeliverySystem& system, int id) {
    for (const Order& order : system.getOrders()) {
        if (order.getId() == id) {
            return &order;
        }
    }

    return nullptr;
}

} // namespace

MainWindow::MainWindow()
    : activeDataPath_(),
      demoProfileActive_(false),
      dataProfileLabel_(nullptr),
      window_(new Fl_Window(1120, 760, "Order Delivery Management")),
      customerInput_(nullptr),
      addressInput_(nullptr),
      contentsInput_(nullptr),
      ordersBrowser_(nullptr),
      courierNameInput_(nullptr),
      courierTypeChoice_(nullptr),
      couriersBrowser_(nullptr),
      orderChoice_(nullptr),
      courierChoice_(nullptr),
      statusOrderChoice_(nullptr),
      statusChoice_(nullptr),
      assignmentsBrowser_(nullptr),
      deliveredBrowser_(nullptr) {

    // Personal and demo profiles are stored in separate files. On the first
    // launch, show the demo profile so the application is immediately usable.
    const std::string personalPath = Storage::userDataPath();
    const std::string demoPath = Storage::demoDataPath();

    if (Storage::load(personalPath, system_)) {
        activeDataPath_ = personalPath;
        demoProfileActive_ = false;
    } else {
        if (!Storage::load(demoPath, system_)) {
            if (!Storage::load(Storage::bundledDemoDataPath(), system_)) {
                system_ = DeliverySystem();
            }
            Storage::save(demoPath, system_);
        }
        activeDataPath_ = demoPath;
        demoProfileActive_ = true;
    }

    window_->begin();

    Fl_Tabs* tabs = new Fl_Tabs(12, 12, 1096, 736);

    // Вкладка заказов
    Fl_Group* ordersTab =
        new Fl_Group(12, 42, 1096, 706, "Orders");

    addSectionLabel(36, 62, 390, "Create a new order");

    addSectionLabel(36, 105, 390, "Customer name");
    customerInput_ = new Fl_Input(36, 128, 390, 34);

    addSectionLabel(36, 177, 390, "Delivery address");
    addressInput_ = new Fl_Input(36, 200, 390, 34);

    addSectionLabel(36, 249, 390, "Order contents");
    contentsInput_ = new Fl_Multiline_Input(36, 272, 390, 150);

    Fl_Button* addOrderButton =
        new Fl_Button(36, 442, 190, 42, "Add order");

    addOrderButton->callback(addOrderCallback, this);

    dataProfileLabel_ = new Fl_Box(36, 500, 390, 24, "Active data profile");
    dataProfileLabel_->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    Fl_Button* personalDataButton = new Fl_Button(36, 532, 120, 38, "My data");
    personalDataButton->callback(personalDataCallback, this);

    Fl_Button* demoDataButton = new Fl_Button(166, 532, 120, 38, "Demo data");
    demoDataButton->callback(demoDataCallback, this);

    Fl_Button* deleteDataButton = new Fl_Button(296, 532, 130, 38, "Delete data");
    deleteDataButton->callback(deleteDataCallback, this);

    addSectionLabel(466, 62, 610, "Active orders");

    ordersBrowser_ = new Fl_Browser(466, 88, 610, 540);
    ordersBrowser_->textsize(14);

    ordersTab->end();

    // Вкладка курьеров
    Fl_Group* couriersTab =
        new Fl_Group(12, 42, 1096, 706, "Couriers");

    addSectionLabel(36, 62, 390, "Add a courier");

    addSectionLabel(36, 105, 390, "Courier name");
    courierNameInput_ = new Fl_Input(36, 128, 390, 34);

    addSectionLabel(36, 177, 390, "Transport type");
    courierTypeChoice_ = new Fl_Choice(36, 200, 390, 34);
    courierTypeChoice_->add("Car");
    courierTypeChoice_->add("Bicycle");
    courierTypeChoice_->add("On foot");
    courierTypeChoice_->value(1);

    Fl_Button* addCourierButton =
        new Fl_Button(36, 250, 190, 42, "Add courier");

    addCourierButton->callback(addCourierCallback, this);

    addSectionLabel(466, 62, 610, "Courier list and availability");

    couriersBrowser_ = new Fl_Browser(466, 88, 610, 540);
    couriersBrowser_->textsize(14);

    couriersTab->end();

    // Вкладка назначения курьеров и изменения статусов
    Fl_Group* assignmentTab =
        new Fl_Group(12, 42, 1096, 706, "Assignment / status");

    addSectionLabel(36, 62, 390, "Assign a courier");

    addSectionLabel(36, 105, 390, "Unassigned order");
    orderChoice_ = new Fl_Choice(36, 128, 390, 34);

    addSectionLabel(36, 177, 390, "Available courier");
    courierChoice_ = new Fl_Choice(36, 200, 390, 34);

    Fl_Button* assignButton =
        new Fl_Button(36, 252, 220, 42, "Assign courier");

    assignButton->callback(assignCourierCallback, this);

    addSectionLabel(36, 330, 390, "Update delivery status");

    addSectionLabel(36, 373, 390, "Active assigned order");
    statusOrderChoice_ = new Fl_Choice(36, 396, 390, 34);

    addSectionLabel(36, 445, 390, "Next status");
    statusChoice_ = new Fl_Choice(36, 468, 390, 34);

    statusChoice_->add("In transit");
    statusChoice_->add("Delivered");
    statusChoice_->value(0);

    Fl_Button* statusButton =
        new Fl_Button(36, 520, 220, 42, "Update status");

    statusButton->callback(updateStatusCallback, this);

    addSectionLabel(466, 62, 610, "Current orders and assignments");

    assignmentsBrowser_ = new Fl_Browser(466, 88, 610, 540);
    assignmentsBrowser_->textsize(14);

    assignmentTab->end();

    // Вкладка завершённых заказов
    Fl_Group* deliveredTab =
        new Fl_Group(12, 42, 1096, 706, "Delivered");

    addSectionLabel(36, 62, 1040, "Completed deliveries");

    deliveredBrowser_ = new Fl_Browser(36, 90, 1040, 540);
    deliveredBrowser_->textsize(14);

    deliveredTab->end();

    tabs->end();

    window_->end();
    window_->resizable(window_);
    window_->size_range(900, 650);

    refreshAll();
    refreshDataProfileLabel();
}

MainWindow::~MainWindow() {
    saveCurrentData();
}

void MainWindow::show() {
    window_->show();
}

void MainWindow::addOrderCallback(Fl_Widget*, void* data) {
    static_cast<MainWindow*>(data)->addOrder();
}

void MainWindow::addCourierCallback(Fl_Widget*, void* data) {
    static_cast<MainWindow*>(data)->addCourier();
}

void MainWindow::assignCourierCallback(Fl_Widget*, void* data) {
    static_cast<MainWindow*>(data)->assignCourier();
}

void MainWindow::updateStatusCallback(Fl_Widget*, void* data) {
    static_cast<MainWindow*>(data)->updateStatus();
}

void MainWindow::personalDataCallback(Fl_Widget*, void* data) {
    static_cast<MainWindow*>(data)->usePersonalData();
}

void MainWindow::demoDataCallback(Fl_Widget*, void* data) {
    static_cast<MainWindow*>(data)->useDemoData();
}

void MainWindow::deleteDataCallback(Fl_Widget*, void* data) {
    static_cast<MainWindow*>(data)->deleteCurrentData();
}

/** @brief Saves the current data to the selected profile file.
 * @return true when the file was written successfully.
 */
bool MainWindow::saveCurrentData() {
    // After Delete data the active file is deliberately absent. Do not recreate
    // it merely because the window is closing; recreate it only after new data
    // has actually been entered.
    if (activeDataPath_.empty()) {
        if (system_.getOrders().empty() && system_.getCouriers().empty()) {
            return true;
        }
        activeDataPath_ = demoProfileActive_
            ? Storage::demoDataPath()
            : Storage::userDataPath();
    }
    const bool saved = Storage::save(activeDataPath_, system_);
    if (!saved) {
        fl_alert("Could not save data. Check file permissions and disk space.");
    }
    return saved;
}

/** @brief Switches to the personal profile, creating an empty one if necessary. */
void MainWindow::usePersonalData() {
    if (!saveCurrentData()) return;

    const std::string path = Storage::userDataPath();
    DeliverySystem personal;
    if (!Storage::load(path, personal)) {
        if (std::filesystem::exists(path)) {
            fl_alert("The personal data file exists but is invalid. It was not overwritten.");
            return;
        }
        personal = DeliverySystem();
        if (!Storage::save(path, personal)) {
            fl_alert("Could not create the personal data file.");
            return;
        }
    }

    system_ = std::move(personal);
    activeDataPath_ = path;
    demoProfileActive_ = false;
    refreshAll();
    refreshDataProfileLabel();
}

/** @brief Switches to the separately persisted demo profile. */
void MainWindow::useDemoData() {
    if (!saveCurrentData()) return;

    const std::string path = Storage::demoDataPath();
    DeliverySystem demo;
    // Prefer the editable session when it exists. If Delete data removed it,
    // load a fresh copy from the immutable demo_data.txt template.
    if (!Storage::load(path, demo)) {
        if (std::filesystem::exists(path)) {
            fl_alert("The demo session file exists but is invalid. It was not overwritten.");
            return;
        }
        if (!Storage::load(Storage::bundledDemoDataPath(), demo) ||
            !Storage::save(path, demo)) {
            fl_alert("Could not restore demo data from data/demo_data.txt.");
            return;
        }
    }

    system_ = std::move(demo);
    activeDataPath_ = path;
    demoProfileActive_ = true;
    refreshAll();
    refreshDataProfileLabel();
}

/** @brief Deletes the active profile file after confirmation.
 * Only the selected profile file is removed. A deleted demo session is
 * restored from the immutable demo fixture the next time Demo data is chosen.
 */
void MainWindow::deleteCurrentData() {
    if (fl_choice("Delete all locally saved records from the active profile?",
                  "Cancel", "Delete data", nullptr) != 1) {
        return;
    }

    if (activeDataPath_.empty()) {
        // The profile was already deleted and has not been edited since.
        system_ = DeliverySystem();
    } else {
        std::error_code ec;
        const bool removed = std::filesystem::remove(activeDataPath_, ec);
        if (ec) {
            fl_alert("Could not delete the active data file. Check file permissions.");
            return;
        }
        (void)removed;
        activeDataPath_.clear();
        system_ = DeliverySystem();
    }
    refreshAll();
    refreshDataProfileLabel();
    fl_message("The active data file was deleted. Demo data can be restored from data/demo_data.txt by pressing Demo data.");
}

/** @brief Shows whether edits are being saved to personal or demo data. */
void MainWindow::refreshDataProfileLabel() {
    if (dataProfileLabel_) {
        dataProfileLabel_->copy_label(
            demoProfileActive_ ? "Active profile: DEMO DATA" : "Active profile: MY DATA");
    }
}

// Добавление заказа
void MainWindow::addOrder() {
    const std::string customer = customerInput_->value();
    const std::string address = addressInput_->value();
    const std::string contents = contentsInput_->value();

    if (customer.empty() || address.empty() || contents.empty()) {
        fl_message(
            "Please fill in the customer, address, and order contents."
        );
        return;
    }

    system_.addOrder(customer, address, contents);

    // Сохраняем изменения после добавления заказа.
    saveCurrentData();

    customerInput_->value("");
    addressInput_->value("");
    contentsInput_->value("");

    refreshAll();
}

/** @brief Adds a courier using the transport type selected in the UI.
 * Validates the name, creates the corresponding derived courier through
 * DeliverySystem, saves the data and refreshes the displayed courier list.
 */
void MainWindow::addCourier() {
    const std::string name = courierNameInput_->value();

    if (name.empty()) {
        fl_message("Please enter the courier name.");
        return;
    }

    const int selectedType = courierTypeChoice_->value();
    const CourierType type =
        selectedType == 0 ? CourierType::Car :
        selectedType == 2 ? CourierType::Foot :
                            CourierType::Bicycle;

    system_.addCourier(name, type);

    // Сохраняем изменения после добавления курьера.
    saveCurrentData();

    courierNameInput_->value("");

    refreshAll();
}

// Назначение курьера
void MainWindow::assignCourier() {
    const int orderIndex = orderChoice_->value();
    const int courierIndex = courierChoice_->value();

    const std::vector<int> orderIds = assignableOrderIds(system_);
    const std::vector<int> courierIds = availableCourierIds(system_);

    if (orderIndex < 0 || courierIndex < 0 ||
        orderIndex >= static_cast<int>(orderIds.size()) ||
        courierIndex >= static_cast<int>(courierIds.size())) {

        fl_message(
            "Select an unassigned order and an available courier."
        );
        return;
    }

    if (!system_.assignCourier(
            orderIds[static_cast<std::size_t>(orderIndex)],
            courierIds[static_cast<std::size_t>(courierIndex)])) {

        fl_message("This order or courier is no longer available.");
        return;
    }

    // Сохраняем изменения после назначения курьера.
    saveCurrentData();

    refreshAll();
}

// Изменение статуса заказа
void MainWindow::updateStatus() {
    const int orderIndex = statusOrderChoice_->value();
    const int statusIndex = statusChoice_->value();

    const std::vector<int> orderIds = activeOrderIds(system_);

    if (orderIndex < 0 ||
        orderIndex >= static_cast<int>(orderIds.size()) ||
        statusIndex < 0 ||
        statusIndex > 1) {

        fl_message(
            "Select an active assigned order and its next status."
        );
        return;
    }

    const OrderStatus nextStatus =
        statusIndex == 0
            ? OrderStatus::InTransit
            : OrderStatus::Delivered;

    if (!system_.updateOrderStatus(
            orderIds[static_cast<std::size_t>(orderIndex)],
            nextStatus)) {

        fl_message(
            "Invalid status change. Use In transit, then Delivered."
        );
        return;
    }

    // Сохраняем изменения после обновления статуса.
    saveCurrentData();

    refreshAll();
}

// Обновление всех элементов интерфейса
void MainWindow::refreshAll() {
    refreshOrders();
    refreshCouriers();
    refreshAssignmentControls();
    refreshDeliveredOrders();
}

// Обновление списка заказов
void MainWindow::refreshOrders() {
    ordersBrowser_->clear();

    for (const Order& order : system_.getOrders()) {
        if (order.getStatus() != OrderStatus::Delivered) {
            ordersBrowser_->add(orderLine(order).c_str());
        }
    }
}

// Обновление списка курьеров
void MainWindow::refreshCouriers() {
    couriersBrowser_->clear();

    for (const auto& courier : system_.getCouriers()) {
        if (!courier) continue;
        std::ostringstream line;

        line << "#" << courier->getId()
             << "  |  " << singleLine(courier->getName())
             << "  |  " << courier->getTypeName()
             << "  |  "
             << (system_.isCourierAvailable(courier->getId())
                     ? "Available"
                     : "Busy");

        couriersBrowser_->add(line.str().c_str());
    }
}

// Обновление элементов назначения курьеров
void MainWindow::refreshAssignmentControls() {
    orderChoice_->clear();
    courierChoice_->clear();
    statusOrderChoice_->clear();
    assignmentsBrowser_->clear();

    const std::vector<int> assignableIds =
        assignableOrderIds(system_);

    for (int id : assignableIds) {
        const Order* order = findOrderById(system_, id);

        if (order != nullptr) {
            std::ostringstream label;

            label << "#" << order->getId()
                  << " - " << singleLine(order->getCustomerName());

            orderChoice_->add(label.str().c_str());
        }
    }

    const std::vector<int> availableIds =
        availableCourierIds(system_);

    for (int id : availableIds) {
        for (const auto& courier : system_.getCouriers()) {
            if (courier && courier->getId() == id) {
                std::ostringstream label;

                label << "#" << courier->getId()
                      << " - " << singleLine(courier->getName())
                      << " (" << courier->getTypeName() << ")";

                courierChoice_->add(label.str().c_str());
                break;
            }
        }
    }

    const std::vector<int> activeIds =
        activeOrderIds(system_);

    for (int id : activeIds) {
        const Order* order = findOrderById(system_, id);

        if (order != nullptr) {
            std::ostringstream label;

            label << "#" << order->getId()
                  << " - " << singleLine(order->getCustomerName());

            statusOrderChoice_->add(label.str().c_str());
            assignmentsBrowser_->add(orderLine(*order).c_str());
        }
    }

    if (orderChoice_->size() > 0) {
        orderChoice_->value(0);
    }

    if (courierChoice_->size() > 0) {
        courierChoice_->value(0);
    }

    if (statusOrderChoice_->size() > 0) {
        statusOrderChoice_->value(0);
    }
}

// Обновление списка доставленных заказов
void MainWindow::refreshDeliveredOrders() {
    deliveredBrowser_->clear();

    for (const Order& order : system_.getOrders()) {
        if (order.getStatus() == OrderStatus::Delivered) {
            deliveredBrowser_->add(orderLine(order).c_str());
        }
    }
}

} // namespace delivery
