import plotly.graph_objects as go
import pandas as pd

# Loads the data with spaces between the bars
data = {
    "from": [0, 43, 68, 90, 111, 147],
    "to":   [23, 48, 70, 91, 127, 199],
    "barheight": [10, 10, 10, 10, 10, 10]
}

# Process's the data with pandas so it works with plotly
df = pd.DataFrame(data)

# Defines labels for entries
custom_labels = ["WIND<br>23%", "NUCLEAR<br>5%", "SOLAR<br>2%", "OTHER<br>1%", "COAL<br>16%", "GAS<br>52%"]

# NEW: Specifies custom colors to match the references
bar_colors = ['#acd7e6', '#abd7e3', '#abd7e3', '#abd4e4', '#407b9c', '#407b9c']

# Creates new plotly figure
figure = go.Figure()

# Adds bar trace with variable widths and consistent heights.
figure.add_trace(
    go.Bar(
        # Calculates midpoint of each bar for x position.
        x=((df["from"] + df["to"]) / 2).to_list(),
        y=df["barheight"],
        # Calculate width of each bar as difference between.
        width=(df["to"] - df["from"]).to_list(),
        # NEW: Uses defined colors as colors for each bar
        marker_color=bar_colors
    )
)

# Updates layout to add custom labels on the x-axis.
figure.update_layout(
    title={
        'text': "<span style='font-size:30px; color:white;'>Even Texas is 32% Fossil Fuel-Free</span><br>"
                "<span style='font-size:20px; color:white;'>Energy generation per year</span>",
        'x': 0.079,
        'xanchor': 'left'
    },
    
    xaxis=dict(
        tickmode='array',
        tickvals=((df["from"] + df["to"]) / 2).to_list(),
        ticktext=custom_labels
    ),

    # NEW: Removes the y-axis and the grid.
    yaxis=dict(
        showticklabels=False,
        showgrid=False,
    ),
    
    # NEW: Sets the background color for the graph
    paper_bgcolor='#72b7d2',  # Outer plot color
    plot_bgcolor='#72b7d2'    # Inner plot color
)

# NEW: Changes x axis text to be white and larger
figure.update_xaxes(tickfont=dict(size=15, color="white"))

# Displays the completed graph.
figure.show()