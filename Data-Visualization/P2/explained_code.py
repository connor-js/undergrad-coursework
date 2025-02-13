import plotly.graph_objects as go
import pandas as pd

# Example DataFrame with your data (replace these with your own values)
data = {
    "from": [0, 3, 6],          # Starting positions for each bar
    "to":   [2, 5, 8],          # Ending positions for each bar
    "barheight": [10, 10, 10]    # Heights for each bar
}
df = pd.DataFrame(data)

# Create a list of custom labels for each x-axis tick.
# Ensure that the number of labels matches the number of bars.
custom_labels = ["Label A", "Label B", "Label C"]

# Create a new Plotly figure
figure = go.Figure()

# Add a bar trace with variable widths and consistent heights.
figure.add_trace(
    go.Bar(
        # Calculate the midpoint of each bar for the x position.
        x=((df["from"] + df["to"]) / 2).to_list(),
        y=df["barheight"],
        # Calculate the width of each bar as the difference between 'to' and 'from'.
        width=(df["to"] - df["from"]).to_list(),
    )
)

# Update the layout to add custom tick labels on the x-axis.
figure.update_layout(
    xaxis=dict(
        tickmode='array',  # Use a custom array of tick positions.
        tickvals=((df["from"] + df["to"]) / 2).to_list(),  # Place ticks at the bar midpoints.
        ticktext=custom_labels  # Replace default tick labels with your custom labels.
    )
)

# Display the figure
figure.show()
