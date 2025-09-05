-- Keep a log of any SQL queries you execute as you solve the mystery.

-- Find crime scene description
SELECT description
FROM crime_scene_reports
WHERE day = 28
AND month = 7
AND year = 2023
AND street = 'Humphrey Street';

-- Check interview
SELECT *
FROM interviews
WHERE year = 2023 AND month = 7 AND day = 28;

-- Check bakery_security_logs
SELECT hour, minute, activity, license_plate
FROM bakery_security_logs
WHERE day = 28
AND month = 7
AND year = 2023
AND hour = 10
AND minute <= 25
AND minute >= 15
AND activity = 'exit'
ORDER BY hour;

-- Check people
SELECT *
FROM people
WHERE license_plate IN (
    SELECT license_plate
    FROM bakery_security_logs
    WHERE day = 28
    AND month = 7
    AND year = 2023
    AND hour = 10
    AND minute <= 25
    AND minute >= 15
    AND activity = 'exit'
);

-- Check atm_transaction
SELECT *
FROM atm_transactions
WHERE account_number IN (
    SELECT account_number
    FROM bank_accounts
    WHERE person_id IN (
        SELECT id
        FROM people
        WHERE license_plate IN (
            SELECT license_plate
            FROM bakery_security_logs
            WHERE day = 28
            AND month = 7
            AND year = 2023
            AND hour = 10
            AND minute <= 25
            AND minute >= 15
            AND activity = 'exit'
        )
    )
)
AND atm_location = 'Leggett Street'
AND transaction_type = 'withdraw'
AND day = 28;

-- Who withdraw money
SELECT *
FROM people
WHERE id IN (
    SElECT bank_accounts.person_id
    FROM bank_accounts
    JOIN atm_transactions ON bank_accounts.account_number = atm_transactions.account_number
    WHERE person_id IN (
        SELECT id
        FROM people
        WHERE license_plate IN (
            SELECT license_plate
            FROM bakery_security_logs
            WHERE day = 28
            AND month = 7
            AND year = 2023
            AND hour = 10
            AND minute <= 25
            AND minute >= 15
            AND activity = 'exit'
        )
    )
    AND atm_location = 'Leggett Street'
    AND transaction_type = 'withdraw'
    AND day = 28
);

-- Check phone calls
SELECT *
FROM phone_calls
WHERE day = 28
AND duration < 60;

-- Check name of phone caller
SELECT phone_calls.id, people.name, phone_calls.caller, duration
FROM people
JOIN phone_calls ON people.phone_number = phone_calls.caller
WHERE day = 28
AND duration < 60;

-- Check name of phone receiver
SELECT people.name, phone_calls.receiver
FROM people
JOIN phone_calls ON people.phone_number = phone_calls.receiver
WHERE phone_calls.id = 233;

-- Check airports
SELECT *
FROM airports
WHERE city = 'Fiftyville';

-- Check flight
SELECT *
FROM flights
WHERE day = 29
ORDER BY hour
LIMIT 1;

-- Check name who take airplane
SELECT name, passport_number
FROM people
WHERE license_plate IN (
    SELECT license_plate
    FROM bakery_security_logs
        WHERE day = 28
        AND month = 7
        AND year = 2023
        AND hour = 10
        AND minute <= 25
        AND minute >= 15
        AND activity = 'exit'
);

SELECT name, people.passport_number, seat
FROM people
JOIN passengers ON people.passport_number = passengers.passport_number
WHERE flight_id = 36;

-- Find destination city
SELECT city
FROM airports
Where id = (
    SELECT destination_airport_id
    FROM flights
    WHERE day = 29
    ORDER BY hour
    LIMIT 1
);
