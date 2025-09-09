# Text Editor with Undo/Redo 

This project is a **C-based text editor application** that supports differential **Undo/Redo** operations. It allows users to load text from a file, perform editing operations (insert/remove), and then undo or redo changes. The updated text can be saved back to an output file.

---

## 📂 Project Structure

* **`P2_1221858_YahyaSarhan_3.c`** – Main source code implementing the text editor logic.
* **`input.txt`** – Input file containing the initial text to be loaded.
* **`output.txt`** – Output file where the modified text will be saved.

---

## 📌 Features

1. **Load Input File**

   * Loads text from `input.txt` into memory.

2. **Print Loaded Text**

   * Displays the initial text loaded from the file.

3. **Insert Strings**

   * Allows insertion of new strings at the end or at a specific position.
   * Inserted words are first enqueued, then pushed onto the **Undo stack**.

4. **Remove Strings**

   * Deletes a specific string from the text and logs the operation in the **Undo stack**.

5. **Undo Operation**

   * Pops the last operation from the **Undo stack** and pushes it onto the **Redo stack**.
   * Reverts the text to its previous state.

6. **Redo Operation**

   * Pops the last undone operation from the **Redo stack** and re-applies it to the text.

7. **Print Undo & Redo Stacks**

   * Displays the contents of both stacks (without clearing them).

8. **Save Updated Text**

   * Saves the modified text to `output.txt`.
   * Clears the Undo/Redo stacks after saving.

9. **Exit Application**

---

## 🖥️ Application Menu

```
1. Load the input file which contains the initial text.
2. Print the loaded text.
3. Insert strings to the text.
4. Remove strings from the text.
5. Perform Undo operation.
6. Perform Redo operation.
7. Print the Undo Stack and the Redo Stack.
8. Save the updated text to the output file.
9. Exit.
```

---

## ⚙️ Data Structures Used

* **Undo Stack** – Stores each operation (word, type, index) to allow reversal.
* **Redo Stack** – Stores undone operations to allow re-application.
* **Queue** – Temporarily stores words for insertion before committing them to text and Undo stack.

---

## 🖥️ Example Workflow

* Initial text from `input.txt`:

  ```
  Welcome to Data Structures and Algorithms.
  ```

* Insert `"Course code is COMP 2421."` → added at the end.

* Remove `"Algorithms"` → word is deleted and stored in Undo stack.

* Perform Undo → restores `"Algorithms"`.

* Perform Redo → deletes `"Algorithms"` again.

---

## 🛠️ Compilation & Execution

### Compile

```bash
gcc P2_1221858_YahyaSarhan_3.c -o text_editor
```

### Run

```bash
./text_editor
```

---

## 📑 Requirements

* **Language**: C
* **Libraries Used**: `stdio.h`, `stdlib.h`, `string.h`
* **Core Concepts**: Stacks (Undo/Redo), Queue (Insert), File I/O

---

## 👨‍🎓 Author

**Name**: Yahya Sarhan
