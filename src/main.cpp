#include <iostream>
#include <string>
#include <vector>

std::vector<std::string> parse_csv_line(const std::string& line)
{
    std::vector<std::string> fields;
    std::string field;
    bool in_quotes = false;

    for (std::size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];

        if (in_quotes) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    field += '"';
                    ++i;
                }
                else {
                    in_quotes = false;
                }
            }
            else {
                field += ch;
            }
        }
        else {
            if (ch == ',') {
                fields.push_back(field);
                field.clear();
            }
            else if (ch == '"') {
                in_quotes = true;
            }
            else {
                field += ch;
            }
        }
    }

    fields.push_back(field);
    return fields;
}

std::string escape_markdown_cell(const std::string& text) {
    std::string result;

    for (char ch : text) {
        if (ch == '|') {
            result += "\\|";
        }
        else {
            result += ch;
        }
    }

    return result;
}

void print_row(const std::vector<std::string>& row) {
    
    std::cout << "|";

    for (std::size_t i = 0; i < row.size(); ++i) {
        std::cout << " " << row[i] << " |";
    }

    std::cout << '\n';
}

void print_separator(const std::size_t size) {
    std::cout << "|";

    for (std::size_t i = 0; i < size; ++i) {
        std::cout << " :--- |";        
    }

    std::cout << '\n';
}

int main() {
    std::string line;
    bool first_line = true;

    while (std::getline(std::cin, line)) {
        std::vector<std::string> row = parse_csv_line(line);

        for (std::string& field : row) {
            field = escape_markdown_cell(field);
        }

        print_row(row);
        if (first_line) {
            print_separator(row.size());
            first_line = false;
        }
    }

    return 0;
}
