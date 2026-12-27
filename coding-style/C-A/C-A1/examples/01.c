unsigned int count_words(char *str)
{
    unsigned int nb_words = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != ' ' && is_word_end(str[i + 1]))
            nb_words++;
    }
    return (nb_words);
}
