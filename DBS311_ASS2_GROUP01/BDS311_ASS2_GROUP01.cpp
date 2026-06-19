


#include <iostream>
#include <occi.h>

using oracle::occi::Environment;
using oracle::occi::Connection;

using namespace oracle::occi;
using namespace std;

// struct declaration
struct ShoppingCart
{
	int product_id;
	double price;
	int quantity;
};

// function prototypes
int mainMenu();
int customerLogin(Connection* conn, int customerId);
int addToCart(Connection* conn, ShoppingCart cart[]);
double findProduct(Connection* conn, int product_id);
void displayProducts(struct ShoppingCart cart[], int productCount);
int checkout(Connection* conn, struct ShoppingCart cart[], int customerId, int productCount);

// main function
int main()
{
	Environment* env = nullptr;
	Connection* conn = nullptr;

	string user = "dbs311_-----";
	string pass = "------";
	string constr = "myoracle12c.senecacollege.ca:1521/oracle12c";

	try {
		env = Environment::createEnvironment(Environment::DEFAULT);
		conn = env->createConnection(user, pass, constr);
		cout << "Connection is successful!" << endl;

		int selection = -1, count = -1, cust_no = -1;
		while (selection != 0) {
			selection = mainMenu();

			if (selection == 1) {
				cout << "Enter the customer ID: ";
				cin >> cust_no;

				if (customerLogin(conn, cust_no) == 0) {
					cout << "The customer does not exist." << endl;
				}
				else {
					ShoppingCart cart[5];
					count = addToCart(conn, cart);
					displayProducts(cart, count);
					checkout(conn, cart, cust_no, count);
				}

			}
		}
		cout << "Good bye!..." << endl;

		env->terminateConnection(conn);
		Environment::terminateEnvironment(env);
	}
	catch (SQLException& sqlExcp) {
		cout << sqlExcp.getErrorCode() << ": " << sqlExcp.getMessage();
	}
	return 0;
}

// function definitions
// this function returns an integer value (0 or 1) which is the selected option by the user from the menu.
int mainMenu()
{
	int selection = 0;

	do {
		cout << "******************** Main Menu ********************" << endl;
		cout << "1) Login" << endl;
		cout << "0) Exit" << endl;

		if (selection != 0 && selection != 1) {
			cout << "You entered a wrong value. Enter an option (0-1): ";
		}
		else {
			cout << "Enter an option (0-1): ";
		}
		cin >> selection;
	} while (selection != 0 && selection != 1);

	return selection;
}

// This function receives an integer value as a customer ID and checks if the customer does exist in the database. Return 1 if customer exists else return 0
int customerLogin(Connection* conn, int customerId)
{
	int found = 0;

	Statement* stmt = conn->createStatement();
	stmt->setSQL("BEGIN find_customer(:1, :2); END;");
	stmt->setInt(1, customerId);
	stmt->registerOutParam(2, Type::OCCIINT, sizeof(found));
	stmt->executeUpdate();
	found = stmt->getInt(2);
	conn->terminateStatement(stmt);

	return found;
}

// this function adds upto 5 products in the cart
int addToCart(Connection* conn, struct ShoppingCart cart[])
{
	int productId, productQty, selection, i;
	ShoppingCart product;
	cout << "-------------- Add Products to Cart --------------" << endl;
	for (i = 0; i < 5; ++i)
	{
		do
		{
			cout << "Enter the product ID: ";
			cin >> productId;

			if (findProduct(conn, productId) == 0)
			{
				cout << "The product does not exist. Try again..." << endl;
			}
		} while (findProduct(conn, productId) == 0);

		cout << "Product Price: " << findProduct(conn, productId) << endl;

		cout << "Enter the product Quantity: ";
		cin >> productQty;
		product.product_id = productId;
		product.price = findProduct(conn, productId);
		product.quantity = productQty;
		cart[i] = product;

		if (i == 4)
		{
			return i + 1;
		}
		else
		{
			do
			{
				cout << "Enter 1 to add more products or 0 to checkout: ";
				cin >> selection;
			} while (selection != 0 && selection != 1);
		}
		if (selection == 0)
			return i + 1;
	}
}

// this function returns the price of the product with the matching product Id. If returned price is 0 then the product does not exist.
double findProduct(Connection* conn, int product_id)
{
	double price = 0;
	Statement* stmt = conn->createStatement();
	stmt->setSQL("BEGIN find_product(:1, :2); END;");
	stmt->setInt(1, product_id);
	stmt->registerOutParam(2, OCCIDOUBLE, sizeof(price));
	stmt->executeUpdate();
	price = stmt->getDouble(2);
	conn->terminateStatement(stmt);

	return price;
}

// this function displays all the products in the cart
void displayProducts(ShoppingCart cart[], int productCount)
{
	double total = 0;
	cout << "------- Ordered Products ---------" << endl;
	for (size_t i = 0; i < productCount; ++i) {
		cout << "---Item " << i + 1 << endl;
		cout << "Product ID: " << cart[i].product_id << endl;
		cout << "Price: " << cart[i].price << endl;
		cout << "Quantity: " << cart[i].quantity << endl;
		total += (cart[i].price * cart[i].quantity);
	}
	cout << "----------------------------------\nTotal: " << total << endl;
}

// this function displays the appropriate message to check out the customer and add new row in the order and order_items table with the appropriate data 
int checkout(Connection* conn, struct ShoppingCart cart[], int customerId, int productCount)
{
	int newOrder = 0, i, rValue = 0;
	char selection;

	do
	{
		cout << "Would you like to checkout? (Y/y or N/n) ";
		cin >> selection;

		if (selection != 'Y' && selection != 'y' && selection != 'N' && selection != 'n')
		{
			cout << "Wrong input. Try again..." << endl;
		}

	} while (selection != 'Y' && selection != 'y' && selection != 'N' && selection != 'n');

	if (selection == 'Y' || selection == 'y')
	{
		Statement* stmt = conn->createStatement();

		stmt->setSQL("BEGIN add_order(:1, :2); END;");
		stmt->setInt(1, customerId);
		stmt->registerOutParam(2, Type::OCCIINT, sizeof(newOrder));
		stmt->executeUpdate();
		newOrder = stmt->getInt(2);

		for (i = 0; i < productCount; i++)
		{
			stmt->setSQL("BEGIN add_order_item(:1, :2, :3, :4, :5); END;");
			stmt->setInt(1, newOrder);
			stmt->setInt(2, i + 1);
			stmt->setInt(3, cart[i].product_id);
			stmt->setInt(4, cart[i].quantity);
			stmt->setDouble(5, cart[i].price);
			stmt->executeUpdate();
		}

		cout << "The order is successfully completed." << endl;
		conn->terminateStatement(stmt);
		rValue = 1;
	}
	else
	{
		cout << "The order is cancelled." << endl;
	}

	return rValue;
}