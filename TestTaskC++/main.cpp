#include "ThreadSafeBuffer.h"
#include <thread>
#include <chrono>
#include <iostream>
#include <condition_variable>
#include <sstream>
#include "main.h"
#include <vector>

void SyncController::notify() {
    std::lock_guard<std::mutex> lock(mtx);
    ready = true;
    cv.notify_one();
}
void SyncController::wait() {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [this]{ return ready; });
}

void showMenu() {
    std::cout << "\n=== Thread-Safe Buffer Management ===" << std::endl;
    std::cout << "1. Add element" << std::endl;
    std::cout << "2. Remove last element" << std::endl;
    std::cout << "3. Remove element by index" << std::endl;
    std::cout << "4. Show buffer contents" << std::endl;
    std::cout << "5. Sort ascending" << std::endl;
    std::cout << "6. Sort descending" << std::endl;
    std::cout << "7. Reverse buffer" << std::endl;
    std::cout << "8. Clear buffer" << std::endl;
    std::cout << "9. Count even/odd positions" << std::endl;
    std::cout << "0. Exit program" << std::endl;
    std::cout << "Choose action: ";
}

void writer_thread(ThreadSafeBuffer& buffer, SyncController& controller) {
    int choice;
    bool running = true;
    
    while (running) {
        showMenu();
        std::cin >> choice;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Error: enter a number!" << std::endl;
            continue;
        }
        
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        try {
            switch (choice) {
                case 1: { // Добавить элемент
                    int number;
                    std::cout << "Enter number to the add: ";
                    
                    std::cin >> number;
                    if (std::cin.fail()) {
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        std::cout << "Error: invalid number!" << std::endl;
                    } else {
                        buffer.push_back(number);
                    }
                    break;
                }
                
                case 2: // Удалить последний элемент
                    if (buffer.empty()) {
                        std::cout << "Buffer is empty!" << std::endl;
                    } else {
                        buffer.pop_back();
                    }
                    break;
                case 3: { // Удалить элемент по индексу
                    if (buffer.empty()) {
                        std::cout << "Buffer is empty!" << std::endl;
                        break;
                    }
                    
                    int index;
                    std::cout << "Current buffer size: " << buffer.size() << std::endl;
                    std::cout << "Enter index to remove (0-" << buffer.size()-1 << "): ";
                    std::cin >> index;
                    
                    if (std::cin.fail()) {
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        std::cout << "Error: enter a number!" << std::endl;
                    } else {
                        int removed = buffer.removeAt(index);
                        std::cout << "Removed element: " << removed << std::endl;
                    }
                    break;
                 case 4: { // Показать содержимое
                    auto data = buffer.read();
                    if (data.empty()) {
                        std::cout << "Buffer is empty." << std::endl;
                    } else {
                        std::cout << "Buffer contents: ";
                        for (int num : data) {
                            std::cout << num << " ";
                        }
                        std::cout << std::endl;
                        std::cout << "Size: " << data.size() << " elements" << std::endl;
                    }
                    break;
                }
                
                case 5: // Сортировка по возрастанию
                    buffer.sort_ascending();
                    std::cout << "Buffer sorted ascending." << std::endl;
                    break;
                    
                case 6: // Сортировка по убыванию
                    buffer.sort_desceding();
                    std::cout << "Buffer sorted descending." << std::endl;
                    break;
                }
                case 7: // Реверсировать
                    buffer.reverse();
                    std::cout << "Buffer reversed." << std::endl;
                    break;
                    
                case 8: // Очистить буфер
                    buffer.clear();
                    std::cout << "Buffer cleared." << std::endl;
                    break;
                    
                case 9: { // Посчитать четные/нечетные позиции
                    auto counts = buffer.count_even_odd_positions();
                    std::cout << "Even position: " << counts.first << std::endl;
                    std::cout << "Odd position: " << counts.second << std::endl;
                    break;
                }
                    
                case 0: // Завершить программу
                    running = false;
                    std::cout << "Exiting program..." << std::endl;
                    break;
                default:
                    std::cout << "Invalid choice! Try again." << std::endl;
                    break;
            }
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << std::endl;
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    
    controller.notify();
}

void reader_thread(ThreadSafeBuffer& buffer, SyncController& controller) {
    controller.wait();
    
    auto data = buffer.read();
    if (!data.empty()) {
        std::cout << "\n=== FINAL BUFFER STATE ===" << std::endl;
        std::cout << "Contents: ";
        for (int num : data) std::cout << num << " ";
        std::cout << "\nSize: " << data.size() << " elements" << std::endl;
    }
}


int main() {

    ThreadSafeBuffer buffer;
    SyncController controller;

    std::cout << "=== Thread-Safe Buffer Management Program ===" << std::endl;
    
    std::thread writer(writer_thread, std::ref(buffer), std::ref(controller));
    std::thread reader(reader_thread, std::ref(buffer), std::ref(controller));

    writer.join();      
    reader.join();  

    std::cout << "Program completed. Press Enter to exit...";
    std::cin.ignore();
    return 0;

}