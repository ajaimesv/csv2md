#include <algorithm>
#include <iomanip>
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

void print_row(
    const std::vector<std::string>& row,
    const std::vector<std::size_t>& column_widths) {
    
    std::cout << "|";

    for (std::size_t i = 0; i < column_widths.size(); ++i) {
        std::string value;

        if (i < row.size()) {
            value = row[i];
        }

        std::cout << " "
                  << std::left << std::setw(static_cast<int>(column_widths[i]))
                  << value
                  << " |";
    }

    std::cout << '\n';
}

void print_separator(const std::vector<std::size_t>& column_widths) {
    std::cout << "|";

    for (std::size_t width : column_widths) {
        std::size_t dash_count = std::max<std::size_t>(3, width);
        std::cout << " " << std::string(dash_count, '-') << " |";
    }

    std::cout << '\n';
}

int main() {
    std::vector<std::vector<std::string>> rows;
    std::vector<std::size_t> column_widths;

    std::string line;

    while (std::getline(std::cin, line)) {
        std::vector<std::string> row = parse_csv_line(line);

        for (std::string& field : row) {
            field = escape_markdown_cell(field);
        }

        if (row.size() > column_widths.size()) {
            column_widths.resize(row.size(), 0);
        }

        for (std::size_t i = 0; i < row.size(); ++i) {
            column_widths[i] = std::max(column_widths[i], row[i].size());
        }

        rows.push_back(row);
    }

    if (rows.empty()) {
        return 0;
    }

    print_row(rows[0], column_widths);
    print_separator(column_widths);

    for (std::size_t i = 1; i < rows.size(); ++i) {
        print_row(rows[i], column_widths);
    }

    return 0;
}
