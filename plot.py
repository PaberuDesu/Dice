import csv
from pathlib import Path
from xml.etree import ElementTree as ET

data = {}
with open('results.csv', newline='') as f:
    for row in csv.DictReader(f):
        data.setdefault(row.pop('dice'), []).append(tuple(map(int, row.values())))

svg = ET.Element('svg', xmlns='http://www.w3.org/2000/svg', viewBox='0 0 1160 936',
                 fill='#183043', attrib={'font-family': 'Segoe UI, sans-serif'})

def text(x, y, value, size=15, anchor='start'):
    ET.SubElement(svg, 'text', x=str(x), y=str(y),
                  attrib={'font-size': str(size), 'text-anchor': anchor}).text = str(value)

def rect(x, y, w, h, color):
    ET.SubElement(svg, 'rect', x=str(x), y=str(y), width=str(w), height=str(h), fill=color)

blue, red = '#217990', '#bd4224'
rect(0, 0, 1160, 936, '#f4f7f9')
text(34, 50, 'Распределение сумм очков', 32)
text(35, 83, 'По 1 000 000 бросков на график   /   по горизонтали – сумма, по вертикали – вероятность')
rect(740, 30, 18, 18, blue)
text(769, 45, 'Эксперимент', 17)
rect(917, 37, 22, 4, red)
text(951, 45, 'Точная вероятность', 17)

for column, sides in enumerate((6, 10)):
    for i in range(1, 4):
        name = f'{i}d{sides}'
        rows = data[name]
        assert [r[0] for r in rows] == list(range(i, sides*i+1))
        assert sum(r[1] for r in rows) == 1000000
        assert sum(r[3] for r in rows) == sides**i
        error = max(abs(h/t-w/n)*100 for _, h, t, w, n in rows)
        print(name, round(error, 5))
        x = 25 + 565*column
        y = 110 + 270*(i-1)
        rect(x, y, 545, 252, 'white')
        text(x+20, y+34, name, 23)
        text(x+520, y+32, f'Средняя сумма  {i*(sides+1)/2:g}'.replace('.', ','), 16, 'end')
        top = 20 if sides == 6 else 12
        for j in range(5):
            level = y+212-39*j
            rect(x+58, level, 470, 1, '#d7e2e8')
            text(x+48, level+5, f'{top*j//4}%', 13, 'end')
        step = 470/len(rows)
        for k, (score, hits, trials, ways, outcomes) in enumerate(rows):
            center = x+58+(k+0.5)*step
            height = 156*100*hits/trials/top
            rect(center-step*.36, y+212-height, step*.72, height, blue)
            rect(center-step*.4, y+211-156*100*ways/outcomes/top, step*.8, 2, red)
            if len(rows) < 24 or score % 2 == 0 or k == 0:
                text(center, y+235, score, 13, 'middle')

ET.ElementTree(svg).write('results.svg', encoding='utf-8')
ET.parse('results.svg')
