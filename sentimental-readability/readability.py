from cs50 import get_string


def main():
    # Prompt the user for some text
    text = get_string("Text: ")

    # Count the number of letters, words, and sentences in the text
    letters = count_letters(text)
    words = count_words(text)
    sentences = count_sentences(text)

    # Compute the Coleman-Liau index
    L = letters * 100 / words
    S = sentences * 100 / words
    index = round(0.0588 * L - 0.296 * S - 15.8)

    # Print the grade level
    if index < 1:
        print("Before Grade 1")
    elif index >= 16:
        print("Grade 16+")
    else:
        print(f"Grade {index}")


def count_letters(text):
    letters_sum = 0
    for i in range(len(text)):
        if text[i].isalpha():
            letters_sum += 1
    return letters_sum


def count_words(text):
    words_sum = 1
    for i in range(len(text)):
        if text[i] == " ":
            words_sum += 1
    return words_sum


def count_sentences(text):
    sentences_sum = 0
    for i in range(len(text)):
        if text[i] == '.' or text[i] == '!' or text[i] == '?':
            sentences_sum += 1
    return sentences_sum


main()
