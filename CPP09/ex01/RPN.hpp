#ifndef RPN_HPP
# define RPN_HPP

# include <string>
# include <stack>

class RPN
{
public:
	RPN();
	RPN(const RPN &other);
	RPN &operator=(const RPN &other);
	~RPN();

	int evaluate(const std::string &expression);

private:
	std::stack<int> _stack;

	bool isOperator(char c) const;
	int  applyOp(char op, int a, int b) const;
};

#endif
