# Překladač a název výsledného binárního souboru
CXX      := g++
TARGET   := game

# Přepínače překladače
# -Wall -Wextra: detailní varování pro čistý kód
# -std=c++17: moderní C++ standard
# -O2: optimalizace výkonu (pro ladění můžeš změnit na -g)
CXXFLAGS := -std=c++17 -Wall -Wextra -O2

# Knihovny potřebné pro běh Raylibu na Linuxu
LDFLAGS  := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

# Automatické nalezení všech .cpp souborů a převod na odpovídající .o objekty
SRCS     := $(wildcard *.cpp)
OBJS     := $(SRCS:.cpp=.o)

# Výchozí pravidlo (spustí se při pouhém zadání 'make')
all: $(TARGET)

# Sestavení výsledného spustitelného souboru z objektů
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) $(LDFLAGS) -o $@

# Kompilace jednotlivých .cpp souborů do .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Spuštění hry (pokud ještě není zkompilováno, nejdříve sestaví)
run: $(TARGET)
	./$(TARGET)

# Vyčištění vygenerovaných souborů
clean:
	rm -f $(OBJS) $(TARGET)

# Deklarace cílů, které nereprezentují reálné soubory
.PHONY: all run clean