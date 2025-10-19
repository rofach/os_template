unsigned int random_unsigned() {
    static unsigned int random_number = 12345;
    random_number = random_number * 1103515245 + 12345;
    return random_number;
}

int random_range(int min, int max) {
    return min + (random_unsigned() % (max - min + 1));
}