# csv2md - csv to markdown converter.

This is a simple program that converts csv content into a markdown table.

Example:

Input csv (via stdin):
```csv
Color,Shape,Animal
Blue,Rectangle,Lion
Red,Circle,Tigre
Yellow,Triangle,Dolphin
```

Output:
```csv
| Color | Shape | Animal |
| :--- | :--- | :--- |
| Blue | Rectangle | Lion |
| Red | Circle | Tigre |
| Yellow | Triangle | Dolphin |
```

Rendered result:

| Color | Shape | Animal |
| :--- | :--- | :--- |
| Blue | Rectangle | Lion |
| Red | Circle | Tigre |
| Yellow | Triangle | Dolphin |
