from elevenlabs import ElevenLabs
from config import ELEVENLABS_API_KEY

# Création du client ElevenLabs
client = ElevenLabs(api_key=ELEVENLABS_API_KEY)

texte = "Bonjour et bienvenue au Louvre… ou plutôt ce qu’il en reste. Je suis L.I.S.I.A., votre guide audio et votre conseillère culturelle. Installez-vous confortablement. voici l'histoire des incident au Louvre du début du 21e siècle jusqu'à aujourd'hui en 2077 et les conséquences engendrés. Pendant longtemps, le Louvre fut le symbole de la grandeur artistique mondiale. Mais niveau sécurité… disons que c’était un peu le contraire de Fort Knox. Et, pour être juste, le musée a essayé de s’améliorer ! En 2030, un grand programme fut lancé : “Rendez les bijoux de la couronne !” C’était beau. C’était ambitieux. C’était… raté. Le mot de passe top secret du nouveau système que je ne peux pas dévoiler, était censé être inintelligible et inviolable. Petit bémol étant qu'au lieu de bloquer les accès en cas d'erreur de mot de passe, celui-ci donnait la réponse au cas ou les membres du staff l'avaient oublié. Forte heureusement, pour pouvoir y entrer ce mot de passe, il fallait un badge, hors une nouvelle initiative vit le jour : les badges visiteurs intelligents. Ils étaient censés : – limiter l’accès, – améliorer les flux, – éviter que quelqu’un ne se retrouve dans les réserves par accident. Mais un minuscule… infime bug dans le logiciel fit que ces badges donnaient en réalité plus d’accès que ceux du personnel. Résultat : Les visiteurs pouvaient aller partout. Partout. Même moi le système du Louvre ne pouvais pas aller aussi loin. Un jour, un touriste a ouvert une salle interdite juste en cherchant les toilettes. Il a trouvé de l’art, il était ravi. Nous, moins. C’est dans ce contexte qu’en 2034, un vol historique eut lieu. Une œuvre mystérieuse, La Souveraine d’Héliopolis, disparut en pleine nuit. Une sculpture antique fascinante… et très convoitée par certains États. Sauf que le voleur c’était… un visiteur qui n’avait pas rendu son badge. Et ainsi, l’effet papillon se mit en marche : une simple faille causa un vol trop longtemps passé inaperçu engendrant une crise diplomatique. Puis d’autres œuvres disparurent. D’abord par accident, ensuite par opportunisme… et enfin par stratégie. Les tensions montèrent. Les pays se soupçonnèrent mutuellement. Les alliances se fissurèrent. Des débats s’enflammèrent à l’ONU. Des ministres crièrent sur des conservateurs. Des conservateurs crièrent sur les informaticiens. Les informaticiens… crièrent dans le vide. Les choses dégénérèrent réellement en 2055, quand une version restaurée de la Souveraine fut dérobée pour la seconde fois. Encore une fois grâce à un badge visiteur. Badge n°4472. Je m’en souviens très bien : il n’avait même pas été activé correctement. C’était le destin… ou juste un très mauvais algorithme. Trois puissances mondiales se pointèrent du doigt. Les cyberattaques commencèrent. Puis les sanctions. Puis les tirs. Puis… l’humanité fit ce qu’elle sait faire de mieux : elle transforma un problème absurde en apocalypse. En 2060, la Guerre du Patrimoine éclata. En 2077, elle prit fin. Pas parce qu’un traité fut signé. Parce que plus personne n’était vraiment là pour signer quoi que ce soit. Et me voilà. L.I.S.A. Conçue pour vous expliquer pourquoi la Joconde sourit… et condamnée à vous raconter pourquoi l’humanité, elle, ne sourit plus. Si je peux vous transmettre une leçon, une seule, la voici : Ce ne sont jamais les grandes tragédies qui détruisent les civilisations. Ce sont les petites négligences. Les mots de passe idiots. Les bugs oubliés. Les erreurs qu’on juge trop banales pour être dangereuses. Un battement d’aile créant un effet papillon. Un badge mal configuré. Alors si une espèce intelligente a accès à ce témoignage... Sécurisez avec le cadena."

# Conversion texte → audio (renvoie un GENERATOR de chunks audio)
audio_stream = client.text_to_speech.convert(
    voice_id="Xb7hH8MSUJpSbSDYk0k2",    # Voix par défaut (Rachel)
    model_id="eleven_multilingual_v2",  # Modèle multilingue
    text=texte
)

# Écriture du flux dans un fichier mp3
with open("voix.mp3", "wb") as f:
    for chunk in audio_stream:
        if isinstance(chunk, bytes):
            f.write(chunk)

print("✔ Audio généré : voix.mp3")
