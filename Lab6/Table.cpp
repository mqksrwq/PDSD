#include "Table.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace
{
    const std::vector<std::string> kContainerNames = {
        "Односвязный список",
        "Класс List",
        "Контейнер list",
        "Контейнер set"
    };

    const std::vector<std::string> kOperationNames = {
        "Создание множества",
        "Мощность",
        "Подмножество A-A",
        "Подмножество B-A",
        "Равенство A-A",
        "Равенство B-A",
        "Объединение",
        "Пересечение",
        "Разность A-B",
        "Разность B-A",
        "Симм. разность"
    };

    std::size_t utf8Length(const std::string &text)
    {
        std::size_t length = 0;
        for (unsigned char ch: text)
        {
            if ((ch & 0b1100'0000) != 0b1000'0000)
            {
                ++length;
            }
        }
        return length;
    }

    std::string padRight(const std::string &text, std::size_t width)
    {
        const std::size_t length = utf8Length(text);
        if (length >= width)
        {
            return text;
        }
        return text + std::string(width - length, ' ');
    }
}

Table::Table(std::size_t elementCount)
    : elementCount_(elementCount),
      data_(kContainerNames.size(), Row(kOperationNames.size(), ""))
{
}

void Table::setValue(ContainerType container,
                     Operation operation,
                     const std::string &value)
{
    data_[toIndex(container)][toIndex(operation)] = value;
}

void Table::setValue(ContainerType container,
                     Operation operation,
                     double value,
                     int precision)
{
    std::ostringstream buffer;
    buffer << std::fixed << std::setprecision(precision) << value << " мс";
    setValue(container, operation, buffer.str());
}

const std::string &Table::getValue(ContainerType container,
                                   Operation operation) const
{
    const auto containerIndex = toIndex(container);
    const auto operationIndex = toIndex(operation);
    if (containerIndex >= data_.size() || operationIndex >= kOperationNames.size())
    {
        throw std::out_of_range("Table index is out of range");
    }

    return data_[containerIndex][operationIndex];
}

void Table::clear()
{
    for (auto &row: data_)
    {
        std::fill(row.begin(), row.end(), "");
    }
}

void Table::print(std::ostream &out) const
{
    const std::size_t operationWidth = 24;
    const std::size_t dataWidth = 20;
    const int cols = 1 + static_cast<int>(kContainerNames.size());

    const std::string operationBorder(operationWidth, '-');
    const std::string dataBorder(dataWidth, '-');
    out << "N = " << elementCount_ << ", среднее время операции (мс)\n";

    for (int i = 0; i < cols; ++i)
    {
        out << "+" << (i == 0 ? operationBorder : dataBorder);
    }
    out << "+\n";

    out << "|" << padRight("Операция", operationWidth);
    for (const auto &name: kContainerNames)
    {
        out << "|" << padRight(name, dataWidth);
    }
    out << "|\n";

    for (int i = 0; i < cols; ++i)
    {
        out << "+" << (i == 0 ? operationBorder : dataBorder);
    }
    out << "+\n";

    for (std::size_t operationIndex = 0; operationIndex < kOperationNames.size(); ++operationIndex)
    {
        out << "|" << padRight(kOperationNames[operationIndex], operationWidth);
        for (std::size_t containerIndex = 0; containerIndex < kContainerNames.size(); ++containerIndex)
        {
            out << "|" << padRight(data_[containerIndex][operationIndex], dataWidth);
        }
        out << "|\n";

        for (int i = 0; i < cols; ++i)
        {
            out << "+" << (i == 0 ? operationBorder : dataBorder);
        }
        out << "+\n";
    }
}

std::size_t Table::getElementCount() const noexcept
{
    return elementCount_;
}

const std::vector<std::string> &Table::containerNames()
{
    return kContainerNames;
}

const std::vector<std::string> &Table::operationNames()
{
    return kOperationNames;
}

std::size_t Table::toIndex(ContainerType container)
{
    return static_cast<std::size_t>(container);
}

std::size_t Table::toIndex(Operation operation)
{
    return static_cast<std::size_t>(operation);
}
