#ifndef DELIVERY_MAIN_WINDOW_H
#define DELIVERY_MAIN_WINDOW_H
#include "model/delivery_system.h"
#include <FL/Fl.H>
#include <FL/Fl_Browser.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Multiline_Input.H>
#include <FL/Fl_Tabs.H>
#include <FL/Fl_Window.H>
#include <string>
namespace delivery {
/** @brief Creates and controls the main application window.
 * The window has tabs for orders, couriers, assignments and delivered orders.
 * It handles user actions, calls DeliverySystem and refreshes the screen.
 */
class MainWindow {
public:
    /** @brief Loads the last personal profile or the demo profile on first launch.
     * Personal and demo records are kept in separate persistent files.
     */
    MainWindow();
    /** @brief Saves the active data profile when the window controller is destroyed. */
    ~MainWindow();
    /** @brief Shows the main FLTK window. */
    void show();
private:
    /** @brief Handles the Add order button event.
     * @param widget FLTK widget that sent the event.
     * @param data Pointer to the MainWindow object.
     */
    static void addOrderCallback(Fl_Widget* widget, void* data);
    /** @brief Handles the Add courier button event.
     * @param widget FLTK widget that sent the event.
     * @param data Pointer to the MainWindow object.
     */
    static void addCourierCallback(Fl_Widget* widget, void* data);
    /** @brief Handles the Assign courier button event.
     * @param widget FLTK widget that sent the event.
     * @param data Pointer to the MainWindow object.
     */
    static void assignCourierCallback(Fl_Widget* widget, void* data);
    /** @brief Handles the Update status button event.
     * @param widget FLTK widget that sent the event.
     * @param data Pointer to the MainWindow object.
     */
    static void updateStatusCallback(Fl_Widget* widget, void* data);
    /** @brief Switches to the user's personal data profile. */
    static void personalDataCallback(Fl_Widget* widget, void* data);
    /** @brief Switches to the editable demo data profile. */
    static void demoDataCallback(Fl_Widget* widget, void* data);
    /** @brief Deletes all records from the currently active local profile. */
    static void deleteDataCallback(Fl_Widget* widget, void* data);
    /** @brief Reads the fields, adds an order and saves the system.
     * Shows a message and stops if a required field is empty.
     */
    void addOrder();
    /** @brief Reads the courier name, adds a courier and saves the system.
     * Shows a message and stops if the name is empty.
     */
    void addCourier();
    /** @brief Assigns the selected available courier to the selected order.
     * Shows a message if the selection is invalid or assignment fails.
     */
    void assignCourier();
    /** @brief Changes the selected active order to the chosen next status.
     * DeliverySystem checks if the status change follows the required order.
     */
    void updateStatus();
    /** @brief Saves the current system to the currently selected profile. */
    bool saveCurrentData();
    /** @brief Loads the personal profile without changing the demo profile. */
    void usePersonalData();
    /** @brief Loads the editable demo profile, seeding it from the fixture if needed. */
    void useDemoData();
    /** @brief Clears the active profile after asking the user to confirm. */
    void deleteCurrentData();
    /** @brief Updates the profile indicator in the interface. */
    void refreshDataProfileLabel();
    /** @brief Refreshes all lists and choice controls in the window. */
    void refreshAll();
    /** @brief Shows all orders that are not delivered. */
    void refreshOrders();
    /** @brief Shows courier ID, name, transport type and Available or Busy state. */
    void refreshCouriers();
    /** @brief Updates waiting orders, free couriers and active assignments. */
    void refreshAssignmentControls();
    /** @brief Shows only orders with Delivered status. */
    void refreshDeliveredOrders();
    DeliverySystem system_; /**< Main data and rules of the application. */
    std::string activeDataPath_; /**< File used to persist the currently selected profile. */
    bool demoProfileActive_; /**< True when edits are saved to the demo session, not personal data. */
    Fl_Box* dataProfileLabel_; /**< Shows which persistent data profile is active. */
    Fl_Window* window_; /**< Main FLTK window. */
    Fl_Input* customerInput_; /**< Input for customer name. */
    Fl_Input* addressInput_; /**< Input for delivery address. */
    Fl_Multiline_Input* contentsInput_; /**< Input for order contents. */
    Fl_Browser* ordersBrowser_; /**< List of orders not yet delivered. */
    Fl_Input* courierNameInput_; /**< Input for courier name. */
    Fl_Choice* courierTypeChoice_; /**< Selects the courier transport type. */
    Fl_Browser* couriersBrowser_; /**< List of couriers and availability. */
    Fl_Choice* orderChoice_; /**< List of orders waiting for a courier. */
    Fl_Choice* courierChoice_; /**< List of available couriers. */
    Fl_Choice* statusOrderChoice_; /**< List of active assigned orders. */
    Fl_Choice* statusChoice_; /**< List of next order statuses. */
    Fl_Browser* assignmentsBrowser_; /**< List of current assignments. */
    Fl_Browser* deliveredBrowser_; /**< List of completed deliveries. */
};
}
#endif
