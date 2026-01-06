import requests
import time
from bs4 import BeautifulSoup
from urllib.parse import urljoin, urlparse
from collections import deque

# ----------------- CONFIG -----------------
BASE_URL = "https://www.parisnanterre.fr"
OUTPUT_FILE = "nanterre_corpus.txt"

MAX_PAGES = 300    # nombre maximal de pages à récupérer
MAX_DEPTH = 3      # profondeur maximale pour explorer les sous-pages
DELAY = 0.5        # pause entre requêtes
HEADERS = {
    "User-Agent": "NanterreBot/1.0 (projet étudiant)"
}

visited = set()
queue = deque()
queue.append((BASE_URL, 0))  # (url, profondeur)

# ----------------- FONCTIONS -----------------

def is_internal(url):
    """Autorise les sous-domaines de parisnanterre.fr"""
    return urlparse(url).netloc.endswith("parisnanterre.fr")

def is_valid_url(url):
    """Filtre les URLs inutiles"""
    blacklist = ["#", "/search", "/login", ".pdf", ".jpg", ".png", ".zip"]
    return not any(bad in url.lower() for bad in blacklist)

def save_text(url, text):
    """Écrit le texte dans le fichier final"""
    if text.strip() == "":
        return
    with open(OUTPUT_FILE, "a", encoding="utf-8") as f:
        f.write("\n\n===== PAGE : " + url + " =====\n\n")
        f.write(text)

# ----------------- CRAWL -----------------

# Écriture initiale du fichier
with open(OUTPUT_FILE, "w", encoding="utf-8") as f:
    f.write("CORPUS UNIVERSITÉ PARIS NANTERRE\n\n")

while queue and len(visited) < MAX_PAGES:
    url, depth = queue.popleft()
    if url in visited or depth > MAX_DEPTH:
        continue
    visited.add(url)
    try:
        print(f"[{len(visited)}/{MAX_PAGES}] Téléchargement :", url)
        r = requests.get(url, headers=HEADERS, timeout=10)
    except:
        continue
    if "text/html" not in r.headers.get("Content-Type", ""):
        continue

    soup = BeautifulSoup(r.text, "html.parser")
    for tag in soup(["script", "style", "noscript", "nav", "footer", "header"]):
        tag.decompose()

    text = soup.get_text(separator="\n", strip=True)
    save_text(url, text)

    # Récupérer les liens internes
    for a in soup.find_all("a", href=True):
        link = urljoin(url, a["href"])
        link = link.split("#")[0]
        if is_internal(link) and link.startswith(BASE_URL) and is_valid_url(link) and link not in visited:
            queue.append((link, depth + 1))

    time.sleep(DELAY)

print("FINI ✅ Corpus enregistré dans", OUTPUT_FILE)
print(f"Téléchargements HTML : {len(visited)} pages")
