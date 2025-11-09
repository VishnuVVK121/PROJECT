import re
def check_phishing(email_text):
    suspicious_patterns = [
        r"urgent",
        r"verify your account",
        r"click here",
        r"update your information",
        r"login immediately",
        r"account suspended",
        r"confirm your password",
        r"limited time",
        r"bank account",
        r"unusual login activity",
        r"storage is almost full",
        r"gift card",
        r"prize",
        r"http[s]?://[^\s]+"   
    ]
    findings = []
    for pattern in suspicious_patterns:
        if re.search(pattern, email_text, re.IGNORECASE):
            findings.append(pattern)
    if findings:
        return ("Potential phishing detected!", findings)
    else:
        return ("No obvious phishing detected.", [])
filename = input("Enter the text file name (e.g., emails.txt): ")
try:
    with open(filename, "r", encoding="utf-8") as f:
        emails = f.read().split("\n\n")
    for i, email in enumerate(emails, start=1):
        print(f"\n--- Email {i} ---")
        print(email.strip())
        result, findings = check_phishing(email)
        print(result)
        if findings:
            print("Suspicious elements found:")
            for f in findings:
                print(" -", f)
except FileNotFoundError:
    print("File not found.Please check the file name and path.")
