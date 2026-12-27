unsigned int vowels_number(char const *str)
{
    unsigned int count = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (is_vowel(str[i]))
            count++;
    }
    return (count);
}
