#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 256
#define MAX_ID   32
#define MAX_NAME 64

typedef struct {
    char item_id[MAX_ID];
    char name[MAX_NAME];
    int quantity;
    int unit_price_cents;
    int stock;
} Item;

void format_dollars(long long cents, char *buf, size_t size) {
    long long abs_cents = cents < 0 ? -cents : cents;
    if (cents < 0) {
        snprintf(buf, size, "-$%lld.%02lld", abs_cents / 100, abs_cents % 100);
    } else {
        snprintf(buf, size, "$%lld.%02lld", abs_cents / 100, abs_cents % 100);
    }
}

void process_csv(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("[ERROR] Could not open file: %s\n", filename);
        return;
    }

    char line[MAX_LINE];
    int row_count = 0;
    int ok_count = 0;
    int error_count = 0;
    long long total_all_cents = 0;
    long long total_ok_cents = 0;

    /* Skip header row */
    if (!fgets(line, sizeof(line), fp)) {
        printf("[VALIDATION] File '%s' is empty. Total: $0.00 (0 cents)\n", filename);
        fclose(fp);
        return;
    }

    printf("\n=== Processing: %s ===\n", filename);
    printf("%-10s | %-10s | %3s | %8s | %5s | %10s | %s\n",
           "ITEM_ID", "NAME", "QTY", "PRICE(c)", "STOCK", "LINE(c)", "STATUS");
    printf("-------------------------------------------------------------------------------\n");

    while (fgets(line, sizeof(line), fp)) {
        /* Remove trailing newline */
        line[strcspn(line, "\r\n")] = '\0';
        if (strlen(line) == 0) continue;

        Item item;
        char *tok_id = strtok(line, ",");
        char *tok_name = strtok(NULL, ",");
        char *tok_qty = strtok(NULL, ",");
        char *tok_price = strtok(NULL, ",");
        char *tok_stock = strtok(NULL, ",");

        if (!tok_id || !tok_name || !tok_qty || !tok_price || !tok_stock) {
            printf("[WARN] Row skipped due to missing field(s).\n");
            error_count++;
            continue;
        }

        strncpy(item.item_id, tok_id, MAX_ID - 1);
        item.item_id[MAX_ID - 1] = '\0';
        strncpy(item.name, tok_name, MAX_NAME - 1);
        item.name[MAX_NAME - 1] = '\0';
        item.quantity = atoi(tok_qty);
        item.unit_price_cents = atoi(tok_price);
        item.stock = atoi(tok_stock);

        row_count++;

        if (item.quantity < 0 || item.unit_price_cents < 0 || item.stock < 0) {
            printf("%-10s | %-10s | %3d | %8d | %5d | %10s | INVALID_NEGATIVE\n",
                   item.item_id, item.name, item.quantity, item.unit_price_cents, item.stock, "N/A");
            error_count++;
            continue;
        }

        long long line_total = (long long)item.quantity * (long long)item.unit_price_cents;
        total_all_cents += line_total;

        if (item.quantity > item.stock) {
            printf("%-10s | %-10s | %3d | %8d | %5d | %10lld | INSUFFICIENT_STOCK\n",
                   item.item_id, item.name, item.quantity, item.unit_price_cents, item.stock, line_total);
            error_count++;
        } else {
            printf("%-10s | %-10s | %3d | %8d | %5d | %10lld | OK\n",
                   item.item_id, item.name, item.quantity, item.unit_price_cents, item.stock, line_total);
            total_ok_cents += line_total;
            ok_count++;
        }
    }

    fclose(fp);

    if (row_count == 0) {
        printf("[VALIDATION] No data rows found in '%s'. Total: $0.00 (0 cents)\n", filename);
        return;
    }

    char buf_all[32], buf_ok[32];
    format_dollars(total_all_cents, buf_all, sizeof(buf_all));
    format_dollars(total_ok_cents, buf_ok, sizeof(buf_ok));

    printf("-------------------------------------------------------------------------------\n");
    printf("Rows parsed: %d | OK: %d | Flagged/Insufficient Stock: %d\n", row_count, ok_count, error_count);
    printf("Grand Total (ALL %d rows): %lld cents (%s)\n", row_count, total_all_cents, buf_all);
    printf("Grand Total (OK rows only): %lld cents (%s)\n", total_ok_cents, buf_ok);
}

int main(int argc, char *argv[]) {
    const char *filename = (argc > 1) ? argv[1] : "practice-data.csv";
    printf("Inventory Billing CLI (Integer Cents Mode)\n");
    process_csv(filename);
    return 0;
}
