from elevenlabs import ElevenLabs
from config import ELEVENLABS_API_KEY

client = ElevenLabs(api_key=ELEVENLABS_API_KEY)

# Récupération de TOUTES les voix
voices = client.voices.get_all()

print("\n=== Voix Françaises ElevenLabs ===\n")

# Filtrer les voix qui contiennent FR dans les labels ou le nom
for voice in voices.voices:
    labels = voice.labels or {}

    is_french = (
        "french" in voice.name.lower()
        or "fr" in voice.name.lower()
        or "french" in str(labels).lower()
        or "fr" in str(labels).lower()
    )

    if is_french:
        print(f"Nom : {voice.name}")
        print(f"ID  : {voice.voice_id}")
        print(f"Preview : {voice.preview_url}")
        print("-" * 40)
