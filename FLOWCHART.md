# Main program flowchart

```mermaid
flowchart TD
    A([Start]) --> B[Display main menu]
    B --> C{Choose option}
    C -->|1| D[Event management]
    C -->|2| E[Student registration]
    C -->|3| F[Booking cancellation]
    C -->|4| G[Generate reports]
    D --> B
    E --> B
    F --> B
    G --> B
    C -->|0| H([Exit])
    C -->|Other| I[Display invalid choice]
    I --> B
```
