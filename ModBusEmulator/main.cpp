#include <ModbusApi.h>
#include <iostream>
#include <iomanip> 

int main()
{
    setlocale(LC_ALL, "Russian");

    try
    {
        ModbusMasterHandle* master = modbus_create();
        modbus_open(master, "COM7", 9600);
        
        std::cout << "Успешное подключение к COM7" << std::endl;

        std::cout << "Отправка запроса на чтение датчика температуры..." << std::endl;
        
        uint16_t outRegisters[2] = {0};
        modbus_read_holding_registers(master, 1, 2, 2, outRegisters);
        uint32_t rawTime = (static_cast<uint32_t>(outRegisters[1]) << 16) | outRegisters[0];
        std::cout << "\tСырое значение времени (Unix): " << rawTime << std::endl;
        
        modbus_read_holding_registers(master, 1, 0, 2, outRegisters);
        uint32_t rawTemp = (static_cast<uint32_t>(outRegisters[1]) << 16) | outRegisters[0];
        int32_t temp = static_cast<int32_t>(rawTemp);
        std::cout << "\tПоказания температуры: " << temp << std::endl;

        std::cout << "Отправка запроса на чтение датчика масла..." << std::endl;
        modbus_read_holding_registers(master, 2, 0, 2, outRegisters);
        uint32_t rawOil = (static_cast<uint32_t>(outRegisters[1]) << 16) | outRegisters[0];
        int32_t oil = static_cast<int32_t>(rawOil);
        std::cout << "\tПоказания датчика масла: " << oil << std::endl;

        std::cout << "Отправка запроса на чтение датчика мощности..." << std::endl;
        modbus_read_holding_registers(master, 3, 0, 2, outRegisters);
        uint32_t rawPower = (static_cast<uint32_t>(outRegisters[1]) << 16) | outRegisters[0];
        int32_t power = static_cast<int32_t>(rawPower);
        std::cout << "\tПоказания датчика мощности: " << power << std::endl;

        std::cout << "Отправка запроса на чтение датчика мотора..." << std::endl;
        modbus_read_holding_registers(master, 4, 0, 2, outRegisters);
        uint32_t rawMotor = (static_cast<uint32_t>(outRegisters[1]) << 16) | outRegisters[0];
        int32_t motor = static_cast<int32_t>(rawMotor);
        std::cout << "\tПоказания датчика: " << motor << std::endl;

        modbus_close(master);
        modbus_destroy(master);
    }
    catch (const std::exception& e)
    {
        std::cerr << "ОШИБКА: " << e.what() << std::endl;
    }

    return 0;
}