import tkinter as tk
from tkinter import messagebox

COMMAND_FILE = "command.txt"
OUTPUT_FILE = "output.txt"

def send_command(cmd):
    with open(COMMAND_FILE, "w") as f:
        f.write(cmd)
    messagebox.showinfo("Command Sent", f"Sent: {cmd}")

def read_output():
    try:
        with open(OUTPUT_FILE, "r") as f:
            return f.read().strip()
    except FileNotFoundError:
        return "No response yet."

def add_bin():
    id = entry_id.get()
    zone = entry_zone.get()
    cap = entry_cap.get()
    th = entry_th.get()
    if id and zone and cap and th:
        send_command(f"ADD {id} {zone} {cap} {th}")
    else:
        messagebox.showwarning("Error", "Please fill all fields!")

def update_bin():
    id = entry_id.get()
    add = entry_fill.get()
    if id and add:
        send_command(f"UPDATE {id} {add}")
    else:
        messagebox.showwarning("Error", "Please enter Bin ID and Fill Amount!")

def collect_bin():
    send_command("COLLECT")

def show_output():
    txt_output.delete("1.0", tk.END)
    txt_output.insert(tk.END, read_output())

# GUI Window
root = tk.Tk()
root.title("Smart Waste Bin System")
root.geometry("400x450")

tk.Label(root, text="Bin ID").grid(row=0, column=0)
entry_id = tk.Entry(root); entry_id.grid(row=0, column=1)

tk.Label(root, text="Zone").grid(row=1, column=0)
entry_zone = tk.Entry(root); entry_zone.grid(row=1, column=1)

tk.Label(root, text="Capacity").grid(row=2, column=0)
entry_cap = tk.Entry(root); entry_cap.grid(row=2, column=1)

tk.Label(root, text="Threshold").grid(row=3, column=0)
entry_th = tk.Entry(root); entry_th.grid(row=3, column=1)

tk.Label(root, text="Add Level").grid(row=4, column=0)
entry_fill = tk.Entry(root); entry_fill.grid(row=4, column=1)

tk.Button(root, text="Add Bin", command=add_bin).grid(row=5, column=0, pady=10)
tk.Button(root, text="Update Fill", command=update_bin).grid(row=5, column=1)
tk.Button(root, text="Collect Bin", command=collect_bin).grid(row=6, column=0, columnspan=2, pady=10)
tk.Button(root, text="Show Output", command=show_output).grid(row=7, column=0, columnspan=2, pady=10)

txt_output = tk.Text(root, height=10, width=50)
txt_output.grid(row=8, column=0, columnspan=2)

root.mainloop()
