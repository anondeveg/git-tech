build:
	g++ -g3 -O0 -Wall -Wextra -ggdb3 main.cpp config.cpp API.cpp ai.cpp -o git-tech -lcpr
run: build
	./git-tech

# Convert MD to HTML
site: run
	pandoc output.md -o index.html --standalone \
		--css=https://cdn.jsdelivr.net/npm/water.css@2/out/water.css \
		--metadata title="Generated Site"

# Build and serve
serve: site
	@echo "Server running at http://localhost:8000"
	@python3 -m http.server 8000
	@sleep 1
	@xdg-open http://localhost:8000 || open http://localhost:8000 || start http://localhost:8000
	@wait
# Full pipeline
all: serve

clean:
	rm -f git-tech output.md index.html *.o
