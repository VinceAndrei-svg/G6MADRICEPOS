-- Clear existing menu items
DELETE FROM menu_items;

-- Insert sample menu items
INSERT INTO menu_items (name, category, size, base_price, notes, active) VALUES
  -- MadRice Specials
  ('Pork Siomai','MadRice Special','Regular',49.00,'',1),
  ('Chicken Siomai','MadRice Special','Regular',49.00,'',1),
  ('Beef Siomai','MadRice Special','Regular',59.00,'',1),

  -- Add-on Toppings
  ('Extra Egg','Add-on Topping','Single',15.00,'',1),
  ('Extra Cheese','Add-on Topping','Single',20.00,'',1),

  -- Side Dishes
  ('French Fries','Side Dish','Medium',45.00,'',1),
  ('French Fries','Side Dish','Large',65.00,'',1),
  ('Hash Brown','Side Dish','Single',35.00,'',1),

  -- Breakfast w/ Egg
  ('Spam w/ Egg','Breakfast','Regular',89.00,'',1),
  ('Hotdog w/ Egg','Breakfast','Regular',79.00,'',1),

  -- Drinks
  ('Soda','Drink','Regular',29.00,'',1),
  ('Soda','Drink','Large',39.00,'',1),
  ('Iced Coffee','Drink','Regular',79.00,'',1),
  ('Iced Coffee','Drink','Large',99.00,'',1),

  -- MadRice Platters
  ('MadRice Platter A','MadRice Platter','Sharing',199.00,'',1),
  ('MadRice Platter B','MadRice Platter','Sharing',249.00,'',1),

  -- Mad Juice
  ('Orange Juice','Mad Juice','Regular',59.00,'',1),
  ('Apple Juice','Mad Juice','Regular',59.00,'',1),

  -- Booky Bear Milk Tea
  ('Classic Milk Tea','Booky Bear Milk Tea','Regular',79.00,'',1),
  ('Classic Milk Tea','Booky Bear Milk Tea','Large',99.00,'',1),

  -- Fruit Juice
  ('Mango Juice','Fruit Juice','Regular',69.00,'',1),
  ('Mango Juice','Fruit Juice','Large',89.00,'',1),

  -- Mad Noodles Classic
  ('Mad Noodles Classic','Mad Noodles','Regular',99.00,'',1),

  -- Mad Noodles Overload
  ('Mad Noodles Overload','Mad Noodles','Large',129.00,'',1),

  -- Mad Noodles All Chicken
  ('Mad Noodles All Chicken','Mad Noodles','Large',139.00,'',1),

  -- Plain Noodles
  ('Plain Noodles','Mad Noodles','Regular',59.00,'',1),

  -- Chicken Sauce
  ('Chicken Sauce','Mad Noodles','Single',25.00,'',1);
