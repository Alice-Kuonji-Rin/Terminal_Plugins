
#include "../include/Plugin.hpp"
#include <stack>

class BracketMatchPlugin : public IPlugin {
public:
    std::string getName() const override {
        return "BracketMatcher";
    }

    // --- 功能1：括号高亮 (寻找配对的括号) ---
    std::vector<HighlightRequest> getHighlights(TextBuffer* buffer, int cursor_row, int cursor_col) override {
        std::vector<HighlightRequest> highlights;

        // 1. 获取光标下的字符
        if (cursor_row >= buffer->getLineCount()) return highlights;
        std::string line = buffer->getLine(cursor_row);
        if (cursor_col >= (int)line.length()) return highlights;

        char current_char = line[cursor_col];

        // 2. 如果是开括号 '('，向后搜索
        if (current_char == '(') {
            // 高亮当前括号(绿色)
            highlights.push_back({cursor_row, cursor_col, "\x1b[42m"}); // 绿底

            // 寻找匹配的 ')'
            auto match = findClosingBracket(buffer, cursor_row, cursor_col);
            if (match.first != -1) {
                highlights.push_back({match.first, match.second, "\x1b[42m"});
            } else {
                // 没找到匹配，把当前括号标红
                highlights[0].color_code = "\x1b[41m"; // 红底
            }
        }
        // 3. 如果是闭括号 ')'，向前搜索
        else if (current_char == ')') {
            highlights.push_back({cursor_row, cursor_col, "\x1b[42m"});
            auto match = findOpeningBracket(buffer, cursor_row, cursor_col);
            if (match.first != -1) {
                highlights.push_back({match.first, match.second, "\x1b[42m"});
            } else {
                 highlights[0].color_code = "\x1b[41m";
            }
        }

        return highlights;
    }

    // --- 功能2：自动补全 (输入 '(' 自动补 ')') ---
    bool onKeyPress(TextBuffer* buffer, int& cursor_row, int& cursor_col, char key) override {
        if (key == '(') {
            // 插入 '('
            buffer->insertChar(cursor_row, cursor_col, '(');
            cursor_col++;
            // 自动插入 ')'
            buffer->insertChar(cursor_row, cursor_col, ')');
            // 光标保持在中间，不用再动了 (因为上面 cursor_col++ 已经把光标移到中间了)
            return true; // 告诉编辑器：我已经处理了，你不要再重复插入 '(' 了
        }
        return false;
    }

private:
    // 具体的搜索算法 (向后找闭括号)
    std::pair<int, int> findClosingBracket(TextBuffer* buffer, int start_row, int start_col) {
        int counter = 1;
        int rows = buffer->getLineCount();
        
        // 从当前位置的下一个字符开始搜
        for (int r = start_row; r < rows; ++r) {
            std::string line = buffer->getLine(r);
            int c_start = (r == start_row) ? start_col + 1 : 0;
            
            for (int c = c_start; c < (int)line.length(); ++c) {
                char ch = line[c];
                if (ch == '(') counter++;
                else if (ch == ')') {
                    counter--;
                    if (counter == 0) return {r, c}; // 找到了
                }
            }
        }
        return {-1, -1}; // 没找到
    }

    // 向前找开括号 (逻辑类似，反向遍历)
    std::pair<int, int> findOpeningBracket(TextBuffer* buffer, int start_row, int start_col) {
        int counter = 1;
        
        for (int r = start_row; r >= 0; --r) {
            std::string line = buffer->getLine(r);
            // 如果是当前行，从光标前一个开始；否则从行尾开始
            int c_start = (r == start_row) ? start_col - 1 : (int)line.length() - 1;
            
            for (int c = c_start; c >= 0; --c) {
                char ch = line[c];
                if (ch == ')') counter++;
                else if (ch == '(') {
                    counter--;
                    if (counter == 0) return {r, c};
                }
            }
        }
        return {-1, -1};
    }
};


extern "C"
{
	IPlugin* create()
	{
		return new BracketMatchPlugin();
	}

	void destroy(IPlugin* p)
	{
		delete p;
	}
}