import warnings
warnings.filterwarnings("ignore", category=Warning)
from flask import Flask, request, jsonify, send_from_directory
import subprocess
import os

app = Flask(__name__)

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
WEB_DIR = os.path.join(BASE_DIR, "web")

# -------------------------
# PAGE HTML PRINCIPALE
# -------------------------
@app.route("/")
def index():
    return send_from_directory(WEB_DIR, "index.html")

# -------------------------
# API POUR LES QUESTIONS
# -------------------------
@app.route("/ask", methods=["POST"])
def ask():
    data = request.get_json()
    question = data.get("question", "")

    if question.strip() == "":
        return jsonify({"response": "Question vide."})

    try:
        # Appel du programme C compilé
        process = subprocess.Popen(
            ["./NanterAssist"],
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True
        )

        # On envoie la question au programme C
        stdout, stderr = process.communicate(question + "\nexit\n", timeout=10)

        if stderr:
            return jsonify({"response": "Erreur C :\n" + stderr})

        return jsonify({"response": stdout})

    except Exception as e:
        return jsonify({"response": "Erreur serveur : " + str(e)})

# -------------------------
if __name__ == "__main__":
    app.run(debug=True)

