#pragma once

#include <cstddef>
#include <iosfwd>
#include <string>
#include <vector>

class Table
{
public:
    enum class ContainerType
    {
        SinglyLinkedList = 0,
        CustomList,
        StdList,
        StdSet,
        Count
    };

    enum class Operation
    {
        CreateSet = 0,
        Size,
        SubsetAA,
        SubsetBA,
        EqualAA,
        EqualBA,
        Union,
        Intersection,
        DifferenceAB,
        DifferenceBA,
        SymmetricDifference,
        Count
    };

    explicit Table(std::size_t elementCount);

    void setValue(ContainerType container,
                  Operation operation,
                  const std::string &value);

    void setValue(ContainerType container,
                  Operation operation,
                  double value,
                  int precision = 6);

    [[nodiscard]] const std::string &getValue(ContainerType container,
                                              Operation operation) const;

    void clear();

    void print(std::ostream &out) const;

    [[nodiscard]] std::size_t getElementCount() const noexcept;

    static const std::vector<std::string> &containerNames();

    static const std::vector<std::string> &operationNames();

private:
    using Row = std::vector<std::string>;

    std::size_t elementCount_;
    std::vector<Row> data_;

    [[nodiscard]] static std::size_t toIndex(ContainerType container);

    [[nodiscard]] static std::size_t toIndex(Operation operation);
};
