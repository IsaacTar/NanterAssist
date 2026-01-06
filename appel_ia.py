import warnings
warnings.filterwarnings("ignore")
import requests
import sys
import os

# Vérification des arguments
if len(sys.argv) < 3:
    print("Usage: python3 appel_ia.py '<question>' '<contexte>'")
    sys.exit(1)

# Clé API depuis la variable d'environnement
API_KEY = os.getenv("MISTRAL_API_KEY")
if not API_KEY:
    print("Erreur : clé API MISTRAL_API_KEY non définie")
    sys.exit(1)

API_URL = "https://api.mistral.ai/v1/chat/completions"

question = sys.argv[1]
context = sys.argv[2]

payload = {
    "model": "mistral-small",
    "messages": [
        {
            "role": "system",
            "content": "Tu réponds uniquement avec les informations fournies. Si l'information n'est pas présente, dis-le clairement."
        },
        {
            "role": "user",
            "content": f"Contexte:\n{context}\n\nQuestion:\n{question}"
        }
    ],
    "temperature": 0.3,
    "max_tokens": 300
}

headers = {
    "Authorization": f"Bearer {API_KEY}",
    "Content-Type": "application/json"
}

try:
    response = requests.post(API_URL, headers=headers, json=payload, timeout=60)
    response.raise_for_status()
    data = response.json()
    print(data["choices"][0]["message"]["content"])
except requests.exceptions.RequestException as e:
    print("Erreur lors de l'appel à l'IA :", e)
