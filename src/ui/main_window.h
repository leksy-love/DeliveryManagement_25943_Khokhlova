#ifndef DELIVERY_MAIN_WINDOW_H
#define DELIVERY_MAIN_WINDOW_H

#include "model/delivery_system.h"

#include <FL/Fl.H>
#include <FL/Fl_Browser.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Multiline_Input.H>
#include <FL/Fl_Tabs.H>
#include <FL/Fl_Window.H>

namespace delivery {

/**
 * @brief Main window with tabs for orders and couriers.
 */
class MainWindow {
public:
    /** @brief Create the main application window. */
    MainWindow();
    /** @brief Show the application window. */
    void show();

private:
    static void addOrderCallback(Fl_Widget*, void* data);
    static void addCourierCallback(Fl_Widget*, void* data);
    static void assignCourierCallback(Fl_Widget*, void* data);
    static void updateStatusCallback(Fl_Widget*, void* data);

    /** @brief Add order from input fields. */
    void addOrder();
    /** @brief Add courier from input field. */
    void addCourier();
    /** @brief Assign selected courier to selected order. */
    void assignCourier();
    /** @brief Update status of selected order. */
    void updateStatus();
    /** @brief Update all lists and controls. */
    void refreshAll();
    /** @brief Update orders list. */
    void refreshOrders();
    /** @brief Update couriers list. */
    void refreshCouriers();
    /** @brief Update assignment controls and active orders. */
    void refreshAssignmentControls();
    /** @brief Update list of delivered orders. */
    void refreshDeliveredOrders();

    DeliverySystem system_;
    Fl_Window* window_;

    Fl_Input* customerInput_;
    Fl_Input* addressInput_;
    Fl_Multiline_Input* contentsInput_;
    Fl_Browser* ordersBrowser_;

    Fl_Input* courierNameInput_;
    Fl_Browser* couriersBrowser_;

    Fl_Choice* orderChoice_;
    Fl_Choice* courierChoice_;
    Fl_Choice* statusOrderChoice_;
    Fl_Choice* statusChoice_;
    Fl_Browser* assignmentsBrowser_;

    Fl_Browser* deliveredBrowser_;
};

} // namespace delivery

#endif // DELIVERY_MAIN_WINDOW_H
