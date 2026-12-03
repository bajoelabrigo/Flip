import json
r = json.load(open('texts_by_template.json', encoding='utf-8'))
cur = {
 'fx-m38-e14': ['INTROS DE LOGO', 'CREA'], 'fx-y23-e02': ['ESCRIBE TU', 'TÍTULO AQUÍ'], 'fx-y23-e05': ['ESTE', 'ES TU', 'TÍTULO'],
 'fx-y23-e07': ['ENTRA Y SALE', 'ANIMACIÓN'], 'fx-y23-e09': ['TÍTULO DE EJEMPLO'], 'fx-y23-e14': ['USA TUS', 'FUENTES'],
 'fx-y23-e16': ['¡Goza!'], 'fx-y23-e20': ['TÍTULO DE', 'EJEMPLO'], 'fx-y34-e03': ['LA FUENTE', 'QUE QUIERAS'],
 'fx-y34-e04': ['ANIMACIÓN', 'SUAAAAVE'], 'fx-y34-e06': ['DISEÑO', 'ÚNICO'], 'fx-y34-e07': ['FÁCIL DE', 'EDITAR'],
 'fx-y34-e08': ['FLORES'], 'fx-y34-e09': ['IDEAS CREATIVAS'], 'fx-y34-e10': ['MIRA', 'NUESTRO TRABAJO'],
 'fx-y34-e11': ['PARA MÁS', 'COSAS GENIALES'], 'fx-y63-e08': ['TÍTULO', 'EJEMPLO'], 'fx-y92-e01': ['TU TÍTULO'],
 'fx-y92-e02': ['ONDA'], 'fx-y92-e04': ['LINDA SONRISA'], 'fx-y92-e05': ['MIRA ESTO'], 'fx-y92-e07': ['FRESCO'],
 'fx-y92-e08': ['ALTA CALIDAD'], 'ig6-swipe-letras': ['SWIPE UP'], 'ytk-barra-temporizador': [],
}
for t, v in cur.items():
    r[t]['letters'] = v
json.dump(r, open('texts_by_template.json', 'w', encoding='utf-8', newline=''), ensure_ascii=False, indent=0)
uniq = sorted({s for v in r.values() for s in v['texts'] + v['letters']})
old = json.load(open('unique.json', encoding='utf-8'))
new = [s for s in uniq if s not in set(old)]
json.dump(uniq, open('unique.json', 'w', encoding='utf-8', newline=''), ensure_ascii=False, indent=0)
json.dump(new, open('unique_extra.json', 'w', encoding='utf-8', newline=''), ensure_ascii=False, indent=0)
print(len(uniq), 'unique;', len(new), 'new:', new)
