\# Installation Guide



\## Prerequisites

\- Ubuntu 20.04 or higher

\- Docker and Docker CLI installed

\- C++17 compiler (g++)

\- CMake

\- libpqxx and libpq-dev



\## Steps

1\. Clone the repository: `git clone <your-repo-url>`

2\. Navigate to the project directory: `cd sis-project`

3\. Copy environment variables: `cp .env.example .env`

4\. Run the orchestration script: `./scripts/start.sh`

5\. The application will build and connect to PostgreSQL automatically.

