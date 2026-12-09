/* ==================================================
   RETAIL SHOP INVENTORY AND BILLING SYSTEM
   C PROGRAMMING MINI PROJECT - PROJECT 8
   ================================================== */

#include <stdio.h>
#include <string.h>

#define MAX 100

/* Storage class example: extern */
int taxRate = 0;
extern int taxRate;

/* Union examples */
union ProductID
{
    char barcode[30];
    char qrCode[30];
};

union Payment
{
    float cash;
    char card[5];
    char upi[40];
};

/* Structure example */
struct Product
{
    int id;
    char name[50];
    float price;
    int quantity;
    int idType;
    union ProductID code;
};

struct Product products[MAX];
int productCount = 0;

/* Function declarations */
void loadProducts(void);
void saveProducts(void);
void addProduct(void);
void displayProducts(void);
void searchProduct(void);
void updateStock(void);
void generateBill(void);
void salesReport(void);
int findProduct(int id);

/* Load product data from file */
void loadProducts(void)
{
    FILE *fp = fopen("products.dat", "rb");

    if (fp != NULL)
    {
        productCount = (int)fread(
            products, sizeof(struct Product), MAX, fp
        );
        fclose(fp);
    }
}

/* Save product data to file */
void saveProducts(void)
{
    FILE *fp = fopen("products.dat", "wb");

    if (fp == NULL)
    {
        printf("File opening error! Products could not be saved.\n");
        return;
    }

    fwrite(products, sizeof(struct Product), productCount, fp);
    fclose(fp);
}

/* Find a product by ID */
int findProduct(int id)
{
    register int i;

    for (i = 0; i < productCount; i++)
    {
        if (products[i].id == id)
            return i;
    }

    return -1;
}

/* Add a new product */
void addProduct(void)
{
    int id;
    int type;

    if (productCount >= MAX)
    {
        printf("Product storage is full!\n");
        return;
    }

    printf("\n========== ADD PRODUCT ==========\n");
    printf("Enter Product ID: ");

    if (scanf("%d", &id) != 1)
        return;

    if (findProduct(id) != -1)
    {
        printf("Product ID already exists!\n");
        return;
    }

    products[productCount].id = id;

    printf("Enter Product Name: ");
    scanf(" %49[^\n]", products[productCount].name);

    printf("Enter Product Price: ");
    if (scanf("%f", &products[productCount].price) != 1)
        return;

    printf("Enter Product Quantity: ");
    if (scanf("%d", &products[productCount].quantity) != 1)
        return;

    if (products[productCount].price < 0 ||
        products[productCount].quantity < 0)
    {
        printf("Invalid price or quantity!\n");
        return;
    }

    printf("\n1. Barcode\n");
    printf("2. QR Code\n");
    printf("Choose identification type: ");

    if (scanf("%d", &type) != 1)
        return;

    if (type == 1)
    {
        products[productCount].idType = 1;
        printf("Enter Barcode: ");
        scanf("%29s", products[productCount].code.barcode);
    }
    else if (type == 2)
    {
        products[productCount].idType = 2;
        printf("Enter QR Code reference: ");
        scanf("%29s", products[productCount].code.qrCode);
    }
    else
    {
        printf("Invalid identification type!\n");
        return;
    }

    productCount++;
    saveProducts();
    printf("\nProduct Added Successfully!\n");
}

/* Display all products */
void displayProducts(void)
{
    register int i;

    printf("\n========== PRODUCT INVENTORY ==========\n");

    if (productCount == 0)
    {
        printf("No products available!\n");
        return;
    }

    printf("\nID\tName\t\tPrice\tQuantity\n");
    printf("---------------------------------------------\n");

    for (i = 0; i < productCount; i++)
    {
        printf("%d\t%-15s %.2f\t%d\n",
               products[i].id,
               products[i].name,
               products[i].price,
               products[i].quantity);

        if (products[i].quantity < 5)
            printf("LOW STOCK ALERT: %s\n", products[i].name);
    }
}

/* Search for a product */
void searchProduct(void)
{
    int id;
    int index;

    printf("\nEnter Product ID: ");
    if (scanf("%d", &id) != 1)
        return;

    index = findProduct(id);

    if (index == -1)
    {
        printf("Product Not Found!\n");
        return;
    }

    printf("\nProduct Found!\n");
    printf("Product ID: %d\n", products[index].id);
    printf("Product Name: %s\n", products[index].name);
    printf("Product Price: %.2f\n", products[index].price);
    printf("Product Quantity: %d\n", products[index].quantity);
}

/* Update product stock */
void updateStock(void)
{
    int id;
    int quantity;
    int index;

    printf("\nEnter Product ID: ");
    if (scanf("%d", &id) != 1)
        return;

    index = findProduct(id);

    if (index == -1)
    {
        printf("Product Not Found!\n");
        return;
    }

    printf("Current Quantity: %d\n", products[index].quantity);
    printf("Enter New Quantity: ");

    if (scanf("%d", &quantity) != 1)
        return;

    if (quantity < 0)
    {
        printf("Invalid Quantity!\n");
        return;
    }

    products[index].quantity = quantity;
    saveProducts();
    printf("Stock Updated Successfully!\n");
}

/* Generate a customer bill */
void generateBill(void)
{
    int id, quantity, index, i;
    int count = 0;
    int choice;
    int cartIndex[MAX];
    int cartQty[MAX];

    float subtotal = 0.0f;
    float discount = 0.0f;
    float tax;
    float total;
    float received = 0.0f;

    auto float itemTotal;
    static int invoiceNumber = 0;

    char customer[50];
    union Payment payment;
    FILE *fp;

    printf("\n========== GENERATE BILL ==========\n");
    printf("Enter Customer Name: ");
    scanf(" %49[^\n]", customer);

    while (1)
    {
        printf("\nEnter Product ID (0 to finish): ");
        if (scanf("%d", &id) != 1)
            return;

        if (id == 0)
            break;

        index = findProduct(id);

        if (index == -1)
        {
            printf("Product Not Found!\n");
            continue;
        }

        printf("Product Name: %s\n", products[index].name);
        printf("Available Stock: %d\n", products[index].quantity);
        printf("Enter Quantity: ");

        if (scanf("%d", &quantity) != 1)
            return;

        if (quantity <= 0 || quantity > products[index].quantity)
        {
            printf("Invalid Quantity or Insufficient Stock!\n");
            continue;
        }

        /* Do not add the same product twice to this bill */
        for (i = 0; i < count; i++)
        {
            if (cartIndex[i] == index)
                break;
        }

        if (i < count)
        {
            printf("This product is already in the bill. Add it only once.\n");
            continue;
        }

        cartIndex[count] = index;
        cartQty[count] = quantity;

        itemTotal = products[index].price * quantity;
        subtotal += itemTotal;
        count++;

        printf("Product Added to Bill!\n");
    }

    if (count == 0)
    {
        printf("No Products Selected!\n");
        return;
    }

    /* Discount and tax calculation */
    if (subtotal >= 1000.0f)
        discount = subtotal * 0.05f;

    tax = (subtotal - discount) * taxRate / 100.0f;
    total = subtotal - discount + tax;

    printf("\nSubtotal: Rs. %.2f\n", subtotal);
    printf("Discount: Rs. %.2f\n", discount);
    printf("Tax: Rs. %.2f\n", tax);
    printf("Total: Rs. %.2f\n", total);

    /* Payment */
    printf("\n========== PAYMENT ==========\n");
    printf("1. Cash\n");
    printf("2. Card\n");
    printf("3. UPI\n");
    printf("Choose Payment Method: ");

    if (scanf("%d", &choice) != 1)
        return;

    if (choice == 1)
    {
        do
        {
            printf("Enter Cash Received: ");
            if (scanf("%f", &payment.cash) != 1)
                return;

            if (payment.cash < total)
                printf("Insufficient Cash! Enter again.\n");
        }
        while (payment.cash < total);
    }
    else if (choice == 2)
    {
        printf("Enter Last 4 Digits of Card: ");
        scanf("%4s", payment.card);
    }
    else if (choice == 3)
    {
        printf("Enter UPI ID: ");
        scanf("%39s", payment.upi);
    }
    else
    {
        printf("Invalid Payment Method!\n");
        return;
    }

    /* Deduct stock only after valid payment */
    for (i = 0; i < count; i++)
    {
        index = cartIndex[i];
        products[index].quantity -= cartQty[i];
    }

    saveProducts();

    /* Print invoice */
    invoiceNumber++;

    printf("\n====================================\n");
    printf("          RETAIL SHOP INVOICE\n");
    printf("====================================\n");
    printf("Invoice Number: %d\n", invoiceNumber);
    printf("Customer Name: %s\n", customer);
    printf("------------------------------------\n");

    for (i = 0; i < count; i++)
    {
        index = cartIndex[i];
        printf("%s x %d = Rs. %.2f\n",
               products[index].name,
               cartQty[i],
               products[index].price * cartQty[i]);
    }

    printf("------------------------------------\n");
    printf("Subtotal: Rs. %.2f\n", subtotal);
    printf("Discount: Rs. %.2f\n", discount);
    printf("Tax: Rs. %.2f\n", tax);
    printf("Total Amount: Rs. %.2f\n", total);

    if (choice == 1)
    {
        received = payment.cash;
        printf("Payment: Cash\n");
        printf("Change: Rs. %.2f\n", received - total);
    }
    else if (choice == 2)
    {
        printf("Payment: Card\n");
        printf("Card ending: %s\n", payment.card);
    }
    else
    {
        printf("Payment: UPI\n");
        printf("UPI ID: %s\n", payment.upi);
    }

    printf("====================================\n");
    printf("       THANK YOU! VISIT AGAIN\n");
    printf("====================================\n");

    /* Save completed sale */
    fp = fopen("sales.dat", "a");

    if (fp != NULL)
    {
        fprintf(fp, "%d %.2f\n", invoiceNumber, total);
        fclose(fp);
    }
    else
    {
        printf("Sales record could not be saved!\n");
    }
}

/* Display sales report */
void salesReport(void)
{
    FILE *fp;
    int invoice;
    int count = 0;
    float amount;
    float totalSales = 0.0f;

    fp = fopen("sales.dat", "r");

    printf("\n========== SALES REPORT ==========\n");

    if (fp == NULL)
    {
        printf("No Sales Records Available!\n");
        return;
    }

    printf("\nInvoice Number\tAmount\n");

    while (fscanf(fp, "%d %f", &invoice, &amount) == 2)
    {
        printf("%d\t\tRs. %.2f\n", invoice, amount);
        totalSales += amount;
        count++;
    }

    fclose(fp);

    printf("----------------------------------\n");
    printf("Total Invoices: %d\n", count);
    printf("Total Sales: Rs. %.2f\n", totalSales);
}

/* Main function */
int main(void)
{
    int choice;

    loadProducts();

    do
    {
        printf("\n====================================\n");
        printf("     RETAIL SHOP INVENTORY SYSTEM\n");
        printf("====================================\n");
        printf("1. Add Product\n");
        printf("2. Display Products\n");
        printf("3. Search Product\n");
        printf("4. Update Stock\n");
        printf("5. Generate Bill\n");
        printf("6. Sales Report\n");
        printf("7. Exit\n");

        printf("\nEnter Your Choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Please enter a number.\n");
            break;
        }

        switch (choice)
        {
            case 1:
                addProduct();
                break;

            case 2:
                displayProducts();
                break;

            case 3:
                searchProduct();
                break;

            case 4:
                updateStock();
                break;

            case 5:
                generateBill();
                break;

            case 6:
                salesReport();
                break;

            case 7:
                printf("\nThank You for Using Our System!\n");
                break;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }

    } while (choice != 7);

    return 0;
}
