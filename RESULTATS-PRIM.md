# Vérification PRIM — 26 novembre 2026

Tests effectués avec le service officiel PRIM. Aucun jeton n'est enregistré dans ce dossier.

- La requête `MonitoringRef=STIF:StopArea:SP:71614:` et `LineRef=STIF:Line::C01376:` a renvoyé HTTP 200, avec les deux directions Nation (quai 22181) et Charles de Gaulle-Étoile (463169).
- La même zone avec `STIF:Line::C01378:` a renvoyé les deux directions Balard (22184) et Créteil-Pointe du Lac (463168).
- La recherche Navitia renvoie `stop_area:IDFM:71614` pour Daumesnil. Passer cet identifiant directement à Stop Monitoring produit une erreur SIRI, même avec HTTP 200. Le sélecteur existant ne convertit pas cet identifiant : il est donc inutilisable en l'état.
- La réponse réelle de Stop Monitoring ne contenait pas `PublishedLineName`, contrairement à l'hypothèse du prototype.
- La réponse réelle de l'API line_reports contient les messages sous `disruptions[*].messages[*].text`, et non sous `line_reports[0].pt_objects[0].messages`. Certaines alertes concernent des ascenseurs et non le trafic des trains ; il faut distinguer ces cas, filtrer les périodes et lier les perturbations aux objets concernés.
- Les réponses d'erreur SIRI peuvent avoir un statut HTTP 200 ; il faut examiner `ErrorCondition`.

Ces tests ne valident pas l'interface ni le plugin complet. Le rendu, la conversion des arrêts, la gestion des erreurs, l'information trafic et la maîtrise du quota restent à corriger avant installation.
