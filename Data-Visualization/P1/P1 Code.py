# libraries
import matplotlib.pyplot as plt
import squarify
import pandas as pd

# Changes text colors and fonts 
plt.rcParams['text.color'] = 'white'
plt.rcParams['axes.labelcolor'] = 'white'
plt.rcParams['xtick.color'] = 'white'
plt.rcParams['ytick.color'] = 'white'
plt.rcParams['font.family'] = 'sans-serif'
plt.rcParams['font.sans-serif'] = ['DejaVu Sans']
plt.rcParams['font.weight'] = 'bold'


# Places the specific background color wanted down
fig = plt.figure(figsize=(8,6), facecolor='#82bdc7')
ax = plt.gca()
ax.set_facecolor('#82bdc7')


cities = [
    "Antwerp\n100 bikes", "Bern\n97", "Paris\n93", "Bordeaux\n54", 
    "Tel Aviv\n52", "Hangzhou\n50", "Oslo\n46", "Helsinki\n42", 
    "Nantes\n40", "Seville\n39", "Nice\n39", "Brussels\n38", 
    "Dublin\n37", "Barcelona\n35", "Singapore\n34"
]

bikes_per_100k = [100, 97, 93, 54, 52, 50, 46, 42, 40, 39, 39, 38, 37, 35, 34]

color_list = [
    "#174d68",  # Chathams Blue
    "#19526c",  # Blumine Blue
    "#1d5572",  # Blumine Blue
    "#3e87a5",  # Steel Blue
    "#418aa7",  # Steel Blue
    "#418daa",  # Steel Blue
    "#66909e",  # Gothic
    "#819590",  # Blue Smoke
    "#8e978b",  # Stack
    "#94988a",  # Lemon Grass
    "#94988a",  # Lemon Grass
    "#989984",  # Lemon Grass
    "#9d9b83",  # Gurkha
    "#a89d7c",  # Donkey Brown
    "#ab9e78"   # Donkey Brown
]


# Create DataFrame
df = pd.DataFrame({'bikes_per_100k': bikes_per_100k, 'group': cities})

# plot it
squarify.plot(sizes=df['bikes_per_100k'], label=df['group'], color=color_list, edgecolor="#82bdc7", linewidth=2,alpha=.8)

plt.title(
    "Rental bicycles per 100,000 people",
    fontsize=16,
    pad= 22,
    loc="left",
)

plt.suptitle(
    "These Cities Are Leading The Worlds\nBike-Sharing Revolution",
    fontsize=23,
    fontweight="bold",
    x=0.126,
    y=0.99,
    ha="left",
)

plt.subplots_adjust(top=0.79)

plt.axis('off')
plt.show()