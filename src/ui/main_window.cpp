#include "main_window.h"

#include <FL/Fl_Box.H>
#include <FL/Fl_Group.H>
#include <FL/fl_ask.H>

#include <sstream>
#include <string>
#include <vector>

namespace delivery {
namespace {

void addSectionLabel(int x, int y, int w, const char* text) {
    Fl_Box* label = new Fl_Box(x, y, w, 22, text);
    label->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
    label->labelfont(FL_BOLD);
}

std::string orderLine(const Order& order) {
    std::ostringstream stream;
    stream << "#" << order.getId() << "  |  " << order.getCustomerName()
           << "  |  " << order.getAddress() << "  |  " << order.getContents()
           << "  |  " << statusToString(order.getStatus());
    if (order.getCourierId() >= 0) {
        stream << "  |  courier #" << order.getCourierId();
    }
    return stream.str();
}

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

std::vector<int> availableCourierIds(const DeliverySystem& system) {
    std::vector<int> ids;
    for (const Courier& courier : system.getCouriers()) {
        if (system.isCourierAvailable(courier.getId())) {
            ids.push_back(courier.getId());
        }
    }
    return ids;
}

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

const Order* findOrderById(const DeliverySystem& system, int id) {
    for (const Order& order : system.getOrders()) {
        if (order.getId() == id) return &order;
    }
    return nullptr;
}

} // namespace

MainWindow::MainWindow()
    : window_(new Fl_Window(1120, 760, "Order Delivery Management")),
      customerInput_(nullptr), addressInput_(nullptr), contentsInput_(nullptr),
      ordersBrowser_(nullptr), courierNameInput_(nullptr), couriersBrowser_(nullptr),
      orderChoice_(nullptr), courierChoice_(nullptr), statusOrderChoice_(nullptr),
      statusChoice_(nullptr), assignmentsBrowser_(nullptr), deliveredBrowser_(nullptr) {

    window_->begin();
    Fl_Tabs* tabs = new Fl_Tabs(12, 12, 1096, 736);

    // Orders tab
    Fl_Group* ordersTab = new Fl_Group(12, 42, 1096, 706, "Orders");
    addSectionLabel(36, 62, 390, "Create a new order");
    addSectionLabel(36, 105, 390, "Customer name");
    customerInput_ = new Fl_Input(36, 128, 390, 34);
    addSectionLabel(36, 177, 390, "Delivery address");
    addressInput_ = new Fl_Input(36, 200, 390, 34);
    addSectionLabel(36, 249, 390, "Order contents");
    contentsInput_ = new Fl_Multiline_Input(36, 272, 390, 150);
    Fl_Button* addOrderButton = new Fl_Button(36, 442, 190, 42, "Add order");
    addOrderButton->callback(addOrderCallback, this);
    addSectionLabel(466, 62, 610, "Active orders");
    ordersBrowser_ = new Fl_Browser(466, 88, 610, 540);
    ordersBrowser_->textsize(14);
    ordersTab->end();

    // Couriers tab
    Fl_Group* couriersTab = new Fl_Group(12, 42, 1096, 706, "Couriers");
    addSectionLabel(36, 62, 390, "Add a courier");
    addSectionLabel(36, 105, 390, "Courier name");
    courierNameInput_ = new Fl_Input(36, 128, 390, 34);
    Fl_Button* addCourierButton = new Fl_Button(36, 180, 190, 42, "Add courier");
    addCourierButton->callback(addCourierCallback, this);
    addSectionLabel(466, 62, 610, "Courier list and availability");
    couriersBrowser_ = new Fl_Browser(466, 88, 610, 540);
    couriersBrowser_->textsize(14);
    couriersTab->end();

    // Assignment and status tab
    Fl_Group* assignmentTab = new Fl_Group(12, 42, 1096, 706, "Assignment / status");
    addSectionLabel(36, 62, 390, "Assign a courier");
    addSectionLabel(36, 105, 390, "Unassigned order");
    orderChoice_ = new Fl_Choice(36, 128, 390, 34);
    addSectionLabel(36, 177, 390, "Available courier");
    courierChoice_ = new Fl_Choice(36, 200, 390, 34);
    Fl_Button* assignButton = new Fl_Button(36, 252, 220, 42, "Assign courier");
    assignButton->callback(assignCourierCallback, this);

    addSectionLabel(36, 330, 390, "Update delivery status");
    addSectionLabel(36, 373, 390, "Active assigned order");
    statusOrderChoice_ = new Fl_Choice(36, 396, 390, 34);
    addSectionLabel(36, 445, 390, "Next status");
    statusChoice_ = new Fl_Choice(36, 468, 390, 34);
    statusChoice_->add("In transit");
    statusChoice_->add("Delivered");
    statusChoice_->value(0);
    Fl_Button* statusButton = new Fl_Button(36, 520, 220, 42, "Update status");
    statusButton->callback(updateStatusCallback, this);

    addSectionLabel(466, 62, 610, "Current orders and assignments");
    assignmentsBrowser_ = new Fl_Browser(466, 88, 610, 540);
    assignmentsBrowser_->textsize(14);
    assignmentTab->end();

    // Delivered orders tab
    Fl_Group* deliveredTab = new Fl_Group(12, 42, 1096, 706, "Delivered");
    addSectionLabel(36, 62, 1040, "Completed deliveries");
    deliveredBrowser_ = new Fl_Browser(36, 90, 1040, 540);
    deliveredBrowser_->textsize(14);
    deliveredTab->end();

    tabs->end();
    window_->end();
    window_->resizable(window_);
    window_->size_range(900, 650);
    refreshAll();
}

void MainWindow::show() { window_->show(); }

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

void MainWindow::addOrder() {
    const std::string customer = customerInput_->value();
    const std::string address = addressInput_->value();
    const std::string contents = contentsInput_->value();

    if (customer.empty() || address.empty() || contents.empty()) {
        fl_message("Please fill in the customer, address, and order contents.");
        return;
    }

    system_.addOrder(customer, address, contents);
    customerInput_->value("");
    addressInput_->value("");
    contentsInput_->value("");
    refreshAll();
}

void MainWindow::addCourier() {
    const std::string name = courierNameInput_->value();
    if (name.empty()) {
        fl_message("Please enter the courier name.");
        return;
    }

    system_.addCourier(name);
    courierNameInput_->value("");
    refreshAll();
}

void MainWindow::assignCourier() {
    const int orderIndex = orderChoice_->value();
    const int courierIndex = courierChoice_->value();
    const std::vector<int> orderIds = assignableOrderIds(system_);
    const std::vector<int> courierIds = availableCourierIds(system_);

    if (orderIndex < 0 || courierIndex < 0 ||
        orderIndex >= static_cast<int>(orderIds.size()) ||
        courierIndex >= static_cast<int>(courierIds.size())) {
        fl_message("Select an unassigned order and an available courier.");
        return;
    }

    if (!system_.assignCourier(orderIds[static_cast<std::size_t>(orderIndex)],
                               courierIds[static_cast<std::size_t>(courierIndex)])) {
        fl_message("This order or courier is no longer available.");
        return;
    }

    refreshAll();
}

void MainWindow::updateStatus() {
    const int orderIndex = statusOrderChoice_->value();
    const int statusIndex = statusChoice_->value();
    const std::vector<int> orderIds = activeOrderIds(system_);

    if (orderIndex < 0 || orderIndex >= static_cast<int>(orderIds.size()) ||
        statusIndex < 0 || statusIndex > 1) {
        fl_message("Select an active assigned order and its next status.");
        return;
    }

    const OrderStatus nextStatus = statusIndex == 0
        ? OrderStatus::InTransit : OrderStatus::Delivered;

    if (!system_.updateOrderStatus(orderIds[static_cast<std::size_t>(orderIndex)],
                                   nextStatus)) {
        fl_message("Invalid status change. Use In transit, then Delivered.");
        return;
    }

    refreshAll();
}

void MainWindow::refreshAll() {
    refreshOrders();
    refreshCouriers();
    refreshAssignmentControls();
    refreshDeliveredOrders();
}

void MainWindow::refreshOrders() {
    ordersBrowser_->clear();
    for (const Order& order : system_.getOrders()) {
        if (order.getStatus() != OrderStatus::Delivered) {
            ordersBrowser_->add(orderLine(order).c_str());
        }
    }
}

void MainWindow::refreshCouriers() {
    couriersBrowser_->clear();
    for (const Courier& courier : system_.getCouriers()) {
        std::ostringstream line;
        line << "#" << courier.getId() << "  |  " << courier.getName()
             << "  |  " << (system_.isCourierAvailable(courier.getId())
                                ? "Available" : "Busy");
        couriersBrowser_->add(line.str().c_str());
    }
}

void MainWindow::refreshAssignmentControls() {
    orderChoice_->clear();
    courierChoice_->clear();
    statusOrderChoice_->clear();
    assignmentsBrowser_->clear();

    const std::vector<int> assignableIds = assignableOrderIds(system_);
    for (int id : assignableIds) {
        const Order* order = findOrderById(system_, id);
        if (order != nullptr) {
            std::ostringstream label;
            label << "#" << order->getId() << " - " << order->getCustomerName();
            orderChoice_->add(label.str().c_str());
        }
    }

    const std::vector<int> availableIds = availableCourierIds(system_);
    for (int id : availableIds) {
        for (const Courier& courier : system_.getCouriers()) {
            if (courier.getId() == id) {
                std::ostringstream label;
                label << "#" << courier.getId() << " - " << courier.getName();
                courierChoice_->add(label.str().c_str());
                break;
            }
        }
    }

    const std::vector<int> activeIds = activeOrderIds(system_);
    for (int id : activeIds) {
        const Order* order = findOrderById(system_, id);
        if (order != nullptr) {
            std::ostringstream label;
            label << "#" << order->getId() << " - " << order->getCustomerName();
            statusOrderChoice_->add(label.str().c_str());
            assignmentsBrowser_->add(orderLine(*order).c_str());
        }
    }

    if (orderChoice_->size() > 0) orderChoice_->value(0);
    if (courierChoice_->size() > 0) courierChoice_->value(0);
    if (statusOrderChoice_->size() > 0) statusOrderChoice_->value(0);
}

void MainWindow::refreshDeliveredOrders() {
    deliveredBrowser_->clear();
    for (const Order& order : system_.getOrders()) {
        if (order.getStatus() == OrderStatus::Delivered) {
            deliveredBrowser_->add(orderLine(order).c_str());
        }
    }
}

} // namespace delivery
