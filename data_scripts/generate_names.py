import random

# Base names: first names and surnames common in Pakistan
FIRST_NAMES = [
    "muhammad", "ahmed", "ali", "hassan", "hussain", "usman", "bilal",
    "hamza", "zain", "omar", "fatima", "ayesha", "zainab", "maryam",
    "khadija", "sana", "hira", "noor", "saad", "faisal", "imran",
    "kamran", "tariq", "shahid", "naveed", "rizwan", "asad", "danish",
    "adnan", "arslan", "awais", "azhar", "babar", "fahad", "farhan",
    "haider", "hammad", "ibrahim", "irfan", "junaid", "kashif", "khalid",
    "mansoor", "moin", "nadeem", "nasir", "osama", "qasim", "raheel",
    "rashid", "sajid", "salman", "shahzad", "shoaib", "sohail", "talha",
    "umair", "waqar", "waseem", "yasir", "yousaf", "zahid", "zubair",
    "aamir", "abdullah", "adeel", "ahsan", "akram", "amir", "anwar",
    "arif", "atif", "ayaz", "basit", "daniyal", "ehsan", "fawad",
    "ghulam", "haroon", "hashim", "jamil", "javed", "kabir", "mubashir",
    "mustafa", "nauman", "rafay", "saleem", "shakeel", "sultan",
    "taimoor", "wahab", "zeeshan", "aaliya", "amna", "anum", "areeba",
    "bushra", "farah", "fiza", "hina", "iqra", "laiba", "mahnoor",
    "mehwish", "nimra", "rabia", "rukhsar", "saba", "samina", "sidra",
    "tahira", "uzma", "zara",
]
LAST_NAMES = [
    "khan", "malik", "sheikh", "butt", "chaudhry", "qureshi", "siddiqui",
    "ansari", "raza", "hashmi", "mirza", "abbasi", "awan", "baig",
    "bhatti", "cheema", "gill", "gondal", "jatt", "kayani", "lodhi",
    "niazi", "rajput", "rana", "sandhu", "tarar", "virk", "warraich",
    "zaidi", "naqvi", "rizvi", "bukhari", "gilani", "shah", "syed",
    "durrani", "yousafzai", "afridi", "bangash", "khattak", "mughal",
    "pasha", "dar", "lone", "mir", "memon", "soomro", "bhutto",
    "chishti", "farooqi", "usmani", "alvi", "iqbal", "akhtar",
    "mehmood", "sabir", "toor", "janjua", "satti",
]

# Each rule: (find, [possible replacements])
RULES = [
    ("a", ["u", "o"]),
    ("u", ["o", "a"]),
    ("o", ["u"]),
    ("h", [""]),
    ("ee", ["i"]),
    ("z", ["j", "s"]),
    ("q", ["k"]),
    ("w", ["v"]),
]

def mutate(name, rng):
    """Apply 0-2 random spelling mutations to a name."""
    for _ in range(rng.randint(0, 2)):
        find, options = rng.choice(RULES)
        if find in name:
            name = name.replace(find, rng.choice(options), 1)
    return name


def make_record(rng):
    """Build one full name: a mutated first name plus a mutated surname."""
    first = mutate(rng.choice(FIRST_NAMES), rng)
    last = mutate(rng.choice(LAST_NAMES), rng)
    return first + " " + last


def generate(n, seed, path):
    """Write n records to a file, one per line. Same seed gives same file."""
    rng = random.Random(seed)
    with open(path, "w") as f:
        for _ in range(n):
            f.write(make_record(rng) + "\n")


if __name__ == "__main__":
    for n in (10000, 25000, 50000, 100000):
        generate(n, 42, "data/names_" + str(n) + ".txt")
        print("wrote data/names_" + str(n) + ".txt")
