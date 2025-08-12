# CS425 Assignment 2: DNS Resolution - Iterative and Recursive Lookup

## Team Members
- **Samyak Singhania (210917)**
- **Sanath Salampuria (210919)**
- **Sharvil Sachin Athaley (210961)**

## Instructions
To perform DNS resolution using our implementation, open a terminal and execute the following commands:

- **Iterative Lookup:**
  ```sh
  python3 dns_resolver.py iterative example.com
  ```

- **Recursive Lookup:**
  ```sh
  python3 dns_resolver.py recursive example.com
  ```

## Implemented Features
- Implemented both **iterative** and **recursive** DNS lookups as specified in the assignment.
- The code gracefully handles **edge cases** such as:
  - Non-existent domain queries.
  - Incorrectly formatted queries.
  - Timeout or unresponsive DNS servers.

## Code Flow
### **Iterative Lookup**
1. Starts from a known list of **root DNS servers**.
2. Queries a root server to get a list of **TLD servers**.
3. Queries a TLD server to get a list of **authoritative name servers**.
4. Queries an authoritative name server to retrieve the final **IP address** of the domain.
5. If at any stage the query fails (timeout or no response), an error message is displayed and the process stops.

### **Recursive Lookup**
1. Directly queries a DNS resolver (e.g., Google DNS, local ISP resolver) for the **NS (name server) records** of the domain.
2. Queries the resolver again to obtain the **A (address) records** of the domain.
3. If a failure occurs, an appropriate error message is displayed.

## Contributions of Team Members
Each team member contributed equally (33.33%) to the project:
- **Samyak Singhania:** Implemented the iterative lookup logic, structured the code, and handled error cases.
- **Sanath Salampuria:** Developed the recursive lookup logic, performed extensive testing, and debugged failures.
- **Sharvil Sachin Athaley:** Documented the code, added meaningful debug messages, and formatted the README.

## Testing
- Successfully tested both **iterative** and **recursive** lookups with valid domains.
- Verified behavior with **non-existent domains** and **malformed queries** to confirm correct error handling.
- Ensured that **timeouts** and **unreachable servers** were properly managed.

## References
- **"Computer Networking: A Top-Down Approach"** by Kurose and Ross.

## Academic Integrity Declaration
We, the undersigned, declare that we have completed this assignment **independently** and have not engaged in any form of plagiarism. All code and documentation are our own work, and external references have been appropriately cited.

---

