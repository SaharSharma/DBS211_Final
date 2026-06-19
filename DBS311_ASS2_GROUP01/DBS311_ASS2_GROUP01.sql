--*****************************
--DBS311 ASSIGNMENT 2 - GROUP 1


--Date : 11 / 28 / 2021

CREATE OR REPLACE PROCEDURE find_customer(customer_id IN NUMBER, found OUT NUMBER) AS
BEGIN
    SELECT COUNT(*)
    INTO found
    FROM customers
    WHERE customer_id = find_customer.customer_id;
EXCEPTION
    WHEN NO_DATA_FOUND THEN
        found := 0;
    WHEN OTHERS THEN
        DBMS_OUTPUT.PUT_LINE('Error!');
END find_customer;
/

CREATE OR REPLACE PROCEDURE find_product (product_id IN NUMBER, price OUT products.list_price%TYPE) AS
BEGIN
    SELECT  list_price
    INTO    price
    FROM    products
    WHERE   product_id = find_product.product_id;
EXCEPTION
    WHEN NO_DATA_FOUND THEN
        price := 0;
    WHEN OTHERS THEN
        DBMS_OUTPUT.PUT_LINE('Error!');
END find_product;
/

CREATE OR REPLACE PROCEDURE add_order(customer_id IN NUMBER, new_order_id OUT NUMBER) AS
BEGIN
    SELECT MAX(order_id) INTO new_order_id
    FROM orders;
    new_order_id:=new_order_id+1;
    INSERT INTO orders
    VALUES(new_order_id, add_order.customer_id, 'Shipped', 56, sysdate);
EXCEPTION
    WHEN OTHERS THEN
        DBMS_OUTPUT.PUT_LINE('Error!');
END;
/

CREATE OR REPLACE PROCEDURE add_order_item(orderId IN order_items.order_id % type, itemId IN order_items.item_id % type, 
productId IN order_items.product_id % type, quantity IN order_items.quantity % type, price IN order_items.unit_price % type) AS
BEGIN
    INSERT INTO order_items
    VALUES(orderId, itemId, productId, quantity, price);
EXCEPTION
    WHEN OTHERS THEN
        DBMS_OUTPUT.PUT_LINE('Error!');
END;
/







