#include <iostream>
#include <fstream>

//Нарушение принципа Барбары Лисков. 
//класс Data не может быть корректно подставлен вместо базового класса Printable во всех случаях. 
//Например, если у объекта Data формат kText, то вызов метода printAsHTML() выбросит исключение.

class Printable {
public:
    virtual ~Printable() = default; 

    virtual std::string printAsHTML() const = 0;// нарушен принцип разделения интерфейсов. Можно разделить на отдельные классы
    virtual std::string printAsText() const = 0;// нарушен принцип разделения интерфейсов. Можно разделить на отдельные классы
    virtual std::string printAsJSON() const = 0;// нарушен принцип разделения интерфейсов. Можно разделить на отдельные классы
};

class Data : public Printable
{
public:
    enum class Format // нарушение принципа открытости/закрытости. Необходимо разбить на отдельные классы по типу формата
    {
        kText,
        kHTML,
        kJSON
    };

    Data(std::string data, Format format)
        : data_(std::move(data)), format_(format) {
    }

    std::string printAsHTML() const override   // нарушен принцип разделения интерфейсов. Можно разделить на отдельные классы
    {
        if (format_ != Format::kHTML) {
            throw std::runtime_error("Invalid format!");
        }
        return "<html>" + data_ + "<html/>";
    }
    std::string printAsText() const override   // нарушен принцип разделения интерфейсов
    {
        if (format_ != Format::kText) {
            throw std::runtime_error("Invalid format!");
        }
        return data_;
    }
    std::string printAsJSON() const override   // нарушен принцип разделения интерфейсов
    {
        if (format_ != Format::kJSON) {
            throw std::runtime_error("Invalid format!");
        }
        return "{ \"data\": \"" + data_ + "\"}";
    }

private:
    std::string data_;
    Format format_;
};

void saveTo(std::ofstream& file, const Printable& printable, Data::Format format)
{
    switch (format)  // нарушение принципа открытости/закрытости. Необходимо разбить на отдельные классы
    {
    case Data::Format::kText:
        file << printable.printAsText();
        break;
    case Data::Format::kJSON:
        file << printable.printAsJSON();
        break;
    case Data::Format::kHTML:
        file << printable.printAsHTML();
        break;
    }
}

void saveToAsHTML(std::ofstream& file, const Printable& printable) {
    saveTo(file, printable, Data::Format::kHTML);
}

void saveToAsJSON(std::ofstream& file, const Printable& printable) {
    saveTo(file, printable, Data::Format::kJSON);
}

void saveToAsText(std::ofstream& file, const Printable& printable) {
    saveTo(file, printable, Data::Format::kText);
}

int main()
{
    return 0;
}

