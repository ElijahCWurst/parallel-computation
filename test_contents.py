import sys
import filecmp

def compare_text_files(file1_path, file2_path):
    """
    Compares two text files to see if their contents are identical.

    Args:
        file1_path (str): The path to the first file.
        file2_path (str): The path to the second file.
    """
    try:
        # filecmp.cmp does a quick and efficient comparison.
        # It returns True if the files are identical, False otherwise.
        are_identical = filecmp.cmp(file1_path, file2_path, shallow=False)

        if are_identical:
            print(f"✅ The contents of '{file1_path}' and '{file2_path}' are identical.")
        else:
            print(f"❌ The contents of '{file1_path}' and '{file2_path}' are different.")

    except FileNotFoundError as e:
        print(f"Error: {e.strerror} - '{e.filename}'")
        print("Please check that both file paths are correct.")
    except Exception as e:
        print(f"An unexpected error occurred: {e}")

if __name__ == "__main__":
    # Check if the user has provided two file paths as command-line arguments.
    if len(sys.argv) != 3:
        print("Usage: python compare_files.py <file1.txt> <file2.txt>")
        sys.exit(1) # Exit the script with an error code

    # Get the file paths from the command-line arguments.
    file1 = sys.argv[1]
    file2 = sys.argv[2]

    compare_text_files(file1, file2)