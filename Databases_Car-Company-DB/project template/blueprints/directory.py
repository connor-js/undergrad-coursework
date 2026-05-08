# directory.py
from flask import Blueprint, render_template, request, redirect, url_for, flash, session, jsonify
from werkzeug.security import generate_password_hash
import mysql.connector
from utils import get_db_connection, login_required, role_required, fetch_all, fetch_one

# Define the blueprint
directory_bp = Blueprint('directory', __name__)

@directory_bp.route('/directory')
@login_required
def directory():
    return redirect(url_for('dashboard.dashboard'))

def role_name(role_id):
    row = fetch_one("SELECT role_name FROM Role WHERE role_id = %s", (role_id,))
    return row['role_name'] if row else ''

def accounting_department_id(default_id=6):
    row = fetch_one("SELECT department_id FROM Department WHERE name = 'Accounting' LIMIT 1")
    return row['department_id'] if row else default_id

def finance_department_id(default_id=5):
    row = fetch_one("SELECT department_id FROM Department WHERE name = 'Financial Services and Loans' LIMIT 1")
    return row['department_id'] if row else default_id

def service_department_id(default_id=4):
    row = fetch_one("SELECT department_id FROM Department WHERE name = 'Maintenance Services' LIMIT 1")
    return row['department_id'] if row else default_id

PAYMENT_METHODS = ('Cash', 'Credit Card', 'Check', 'Bank Transfer', 'Financing')
LOAN_PAYMENT_METHODS = ('Cash', 'Credit Card', 'Check', 'Bank Transfer')
ACCOUNTING_TYPES = ('Expense', 'Other')
VEHICLE_CONDITIONS = ('New', 'Used')
VEHICLE_STATUSES = ('Available', 'Sold', 'Removed')
# 'Paid' is set automatically by add_loan_payment() when the outstanding
# balance reaches zero; it is also offered to finance staff in the form.
LOAN_STATUSES = ('Pending', 'Approved', 'Rejected', 'Paid')
PAGE_SIZE = 20
MAX_LIMIT = 5000
CHOICE_LIMIT = 5

def page_limit(param_name='limit'):
    try:
        requested = int(request.values.get(param_name, PAGE_SIZE))
    except (TypeError, ValueError):
        requested = PAGE_SIZE
    return max(PAGE_SIZE, min(requested, MAX_LIMIT))

def fetch_limited(query, params=(), limit=None):
    limit = limit or PAGE_SIZE
    rows = fetch_all(f"{query}\nLIMIT %s", tuple(params) + (limit + 1,))
    return rows[:limit], len(rows) > limit

def next_limit_url(endpoint, limit_name, limit):
    args = request.args.to_dict(flat=True)
    args[limit_name] = str(limit + PAGE_SIZE)
    return url_for(endpoint, **args)

def list_context(prefix, endpoint, rows, has_more, limit, limit_name='limit'):
    return {
        f'{prefix}_shown_count': len(rows),
        f'{prefix}_limit': limit,
        f'{prefix}_has_more': has_more,
        f'{prefix}_next_url': next_limit_url(endpoint, limit_name, limit) if has_more else None
    }

def require_choice(value, allowed, label):
    if value not in allowed:
        raise ValueError(f"{label} must be one of: {', '.join(allowed)}.")
    return value

def require_positive_decimal(value, label, allow_zero=False):
    try:
        number = float(value)
    except (TypeError, ValueError):
        raise ValueError(f"{label} must be a number.")
    if number < 0 or (number == 0 and not allow_zero):
        raise ValueError(f"{label} must be greater than zero.")
    return value

def require_positive_int(value, label, min_value=None, max_value=None, allow_zero=False):
    try:
        number = int(value)
    except (TypeError, ValueError):
        raise ValueError(f"{label} must be a whole number.")
    if number < 0 or (number == 0 and not allow_zero):
        raise ValueError(f"{label} must be greater than zero.")
    if min_value is not None and number < min_value:
        raise ValueError(f"{label} must be at least {min_value}.")
    if max_value is not None and number > max_value:
        raise ValueError(f"{label} must be at most {max_value}.")
    return value

def normalize_phone(phone):
    digits = ''.join(ch for ch in (phone or '') if ch.isdigit())
    if len(digits) != 10:
        raise ValueError("Phone numbers must be 10 digits, for example 5551234567.")
    return digits

def phone_values(value):
    return [normalize_phone(phone) for phone in split_csv(value)]

def normalize_vehicle_vin(value):
    raw = (value or '').strip().upper().replace(' ', '')
    if raw.startswith('VIN'):
        raw = raw[3:]
    if len(raw) != 14 or not raw.isdigit():
        raise ValueError("VIN must be exactly 14 digits. The app adds the VIN prefix automatically.")
    return f"VIN{raw}"

@directory_bp.route('/customers', methods=['GET', 'POST'])
@login_required
def customers():
    # Per requirement 3, every staff role can register/update customer records;
    # Accountants are intentionally read-only here so the ledger team cannot
    # alter source customer data.
    try:
        if request.method == 'POST':
            action = request.form.get('action')
            if action in ('create', 'update') and session.get('role_name') == 'Accountant':
                flash("Accountants can view customers but cannot change customer records.", "error")
            elif action in ('create', 'update'):
                if action == 'create':
                    phones = phone_values(request.form.get('phones'))
                    conn = get_db_connection()
                    cursor = conn.cursor()
                    cursor.execute(
                        "INSERT INTO Customer (name, address, email) VALUES (%s, %s, %s)",
                        (request.form['name'], request.form.get('address'), request.form.get('email'))
                    )
                    customer_id = cursor.lastrowid
                    for phone in phones:
                        cursor.execute(
                            "INSERT INTO CustomerPhone (customer_id, phone) VALUES (%s, %s)",
                            (customer_id, phone)
                        )
                    conn.commit()
                    cursor.close()
                    conn.close()
                    flash("Customer added.", "success")
                else:
                    phones = phone_values(request.form.get('phones'))
                    conn = get_db_connection()
                    cursor = conn.cursor()
                    cursor.execute(
                        "UPDATE Customer SET name=%s, address=%s, email=%s WHERE customer_id=%s",
                        (
                            request.form['name'],
                            request.form.get('address'),
                            request.form.get('email'),
                            request.form['customer_id']
                        )
                    )
                    cursor.execute("DELETE FROM CustomerPhone WHERE customer_id=%s", (request.form['customer_id'],))
                    for phone in phones:
                        cursor.execute(
                            "INSERT INTO CustomerPhone (customer_id, phone) VALUES (%s, %s)",
                            (request.form['customer_id'], phone)
                        )
                    conn.commit()
                    cursor.close()
                    conn.close()
                    flash("Customer updated.", "success")

        q = request.values.get('q', '')
        params = ()
        where = ""
        if q:
            q_digits = ''.join(ch for ch in q if ch.isdigit())
            where = """
            WHERE c.name LIKE %s OR c.email LIKE %s OR c.address LIKE %s
               OR CAST(c.customer_id AS CHAR) LIKE %s OR cp.phone LIKE %s
            """
            like = f"%{q}%"
            digit_like = f"%{q_digits}%" if q_digits else "__no_phone_match__"
            params = (like, like, like, like, digit_like)

        customer_limit = page_limit('customer_limit')
        history_limit = page_limit('history_limit')
        customers_data, customers_has_more = fetch_limited(
            f"""
            SELECT c.customer_id, c.name, c.address, c.email,
                   GROUP_CONCAT(cp.phone SEPARATOR ', ') AS phones
            FROM Customer c
            LEFT JOIN CustomerPhone cp ON c.customer_id = cp.customer_id
            {where}
            GROUP BY c.customer_id, c.name, c.address, c.email
            ORDER BY c.name
            """,
            params,
            customer_limit
        )
        histories, histories_has_more = fetch_limited(
            """
            SELECT c.name AS customer_name, 'Sale' AS record_type, v.vin, s.sale_date AS record_date, s.sale_price AS amount
            FROM Sales s
            JOIN Customer c ON s.customer_id = c.customer_id
            JOIN Vehicle v ON s.vehicle_id = v.vehicle_id
            UNION ALL
            SELECT c.name, 'Service', v.vin, sv.service_date, sv.cost
            FROM Service sv
            JOIN Customer c ON sv.customer_id = c.customer_id
            JOIN Vehicle v ON sv.vehicle_id = v.vehicle_id
            UNION ALL
            SELECT c.name, 'Loan', v.vin, NULL, l.amount
            FROM Loan l
            JOIN Customer c ON l.customer_id = c.customer_id
            JOIN Vehicle v ON l.vehicle_id = v.vehicle_id
            ORDER BY customer_name, record_type
            """,
            (),
            history_limit
        )
        return render_template(
            'customers.html',
            customers=customers_data,
            histories=histories,
            q=q,
            **list_context('customers', 'directory.customers', customers_data, customers_has_more, customer_limit, 'customer_limit'),
            **list_context('histories', 'directory.customers', histories, histories_has_more, history_limit, 'history_limit')
        )
    except mysql.connector.Error as err:
        flash(f"MySQL Error: {err}", "error")
        return render_template('customers.html', customers=[], histories=[], q='')
    except ValueError as err:
        flash(str(err), "error")
        return redirect(url_for('directory.customers'))

@directory_bp.route('/vehicles', methods=['GET', 'POST'])
@login_required
def vehicles():
    try:
        if request.method == 'POST':
            if not sales_or_admin():
                flash("Only sales staff or administrators can change inventory.", "error")
                return redirect(url_for('directory.vehicles'))
            action = request.form.get('action')
            if action == 'create':
                execute_simple(
                    """
                    INSERT INTO Vehicle (make, model, year, vin, price, mileage, condition_type, status)
                    VALUES (%s, %s, %s, %s, %s, %s, %s, %s)
                    """,
                    vehicle_form_values()
                )
                flash("Vehicle added.", "success")
            elif action == 'update':
                execute_simple(
                    """
                    UPDATE Vehicle
                    SET make=%s, model=%s, year=%s, vin=%s, price=%s, mileage=%s, condition_type=%s, status=%s
                    WHERE vehicle_id=%s
                    """,
                    vehicle_form_values() + (request.form['vehicle_id'],)
                )
                flash("Vehicle updated.", "success")
            elif action == 'remove':
                execute_simple("UPDATE Vehicle SET status='Removed' WHERE vehicle_id=%s", (request.form['vehicle_id'],))
                flash("Vehicle removed from inventory.", "success")

        q = request.values.get('q', '')
        params = ()
        where = ""
        if q:
            where = """
            WHERE make LIKE %s OR model LIKE %s OR vin LIKE %s OR status LIKE %s
               OR condition_type LIKE %s OR CAST(vehicle_id AS CHAR) LIKE %s
               OR CAST(year AS CHAR) LIKE %s
            """
            like = f"%{q}%"
            params = (like, like, like, like, like, like, like)
        limit = page_limit()
        vehicles_data, vehicles_has_more = fetch_limited(f"SELECT * FROM Vehicle {where} ORDER BY vehicle_id", params, limit)
        return render_template(
            'vehicles.html',
            vehicles=vehicles_data,
            q=q,
            **list_context('vehicles', 'directory.vehicles', vehicles_data, vehicles_has_more, limit)
        )
    except mysql.connector.Error as err:
        flash(f"MySQL Error: {err}", "error")
        return render_template('vehicles.html', vehicles=[], q='')
    except ValueError as err:
        flash(str(err), "error")
        return redirect(url_for('directory.vehicles'))

@directory_bp.route('/sales', methods=['GET', 'POST'])
@role_required('Sales Staff')
def sales():
    try:
        if request.method == 'POST':
            # Validate before opening a DB connection so a bad form does not
            # leave a connection dangling on the ValueError path.
            vehicle_id = request.form['vehicle_id']
            require_positive_decimal(request.form.get('sale_price'), "Sale price")
            payment_method = require_choice(request.form.get('payment_method'), PAYMENT_METHODS, "Payment method")
            conn = get_db_connection()
            cursor = conn.cursor(dictionary=True)
            try:
                cursor.execute("SELECT status FROM Vehicle WHERE vehicle_id=%s", (vehicle_id,))
                vehicle = cursor.fetchone()
                if not vehicle or vehicle['status'] != 'Available':
                    flash("Selected vehicle is not available.", "error")
                else:
                    cursor.execute(
                        """
                        INSERT INTO Sales (customer_id, vehicle_id, user_id, department_id, sale_price, sale_date, payment_method, financing_option)
                        VALUES (%s, %s, %s, %s, %s, %s, %s, %s)
                        """,
                        (
                            request.form['customer_id'],
                            vehicle_id,
                            request.form['user_id'],
                            request.form['department_id'],
                            request.form['sale_price'],
                            request.form['sale_date'],
                            payment_method,
                            1 if request.form.get('financing_option') else 0
                        )
                    )
                    sale_id = cursor.lastrowid
                    cursor.execute("UPDATE Vehicle SET status='Sold' WHERE vehicle_id=%s", (vehicle_id,))
                    cursor.execute(
                        "INSERT INTO Accounting (type, amount, transaction_date, department_id, reference_type, reference_id) VALUES ('Sales', %s, %s, %s, 'Sales', %s)",
                        (request.form['sale_price'], request.form['sale_date'], request.form['department_id'], sale_id)
                    )
                    conn.commit()
                    flash("Sale recorded and vehicle marked sold.", "success")
            finally:
                cursor.close()
                conn.close()

        q = request.values.get('q', '')
        start_date = request.values.get('start_date', '')
        end_date = request.values.get('end_date', '')
        where_parts = []
        params = []
        if q:
            where_parts.append("""
            (CAST(s.sale_id AS CHAR) LIKE %s OR c.name LIKE %s OR c.email LIKE %s
             OR v.make LIKE %s OR v.model LIKE %s OR v.vin LIKE %s
             OR e.name LIKE %s OR d.name LIKE %s OR s.payment_method LIKE %s
             OR CAST(s.sale_price AS CHAR) LIKE %s)
            """)
            like = f"%{q}%"
            params.extend([like] * 10)
        if start_date:
            where_parts.append("s.sale_date >= %s")
            params.append(start_date)
        if end_date:
            where_parts.append("s.sale_date <= %s")
            params.append(end_date)
        where_sql = "WHERE " + " AND ".join(where_parts) if where_parts else ""

        limit = page_limit()
        sales_data, sales_has_more = fetch_limited(
            f"""
            SELECT s.sale_id, c.name AS customer, CONCAT(v.year, ' ', v.make, ' ', v.model) AS vehicle,
                   v.vin, e.name AS employee, d.name AS department, s.sale_price, s.sale_date,
                   s.payment_method, s.financing_option
            FROM Sales s
            JOIN Customer c ON s.customer_id = c.customer_id
            JOIN Vehicle v ON s.vehicle_id = v.vehicle_id
            JOIN `User` e ON s.user_id = e.user_id
            JOIN Department d ON s.department_id = d.department_id
            {where_sql}
            ORDER BY s.sale_date DESC
            """,
            tuple(params),
            limit
        )
        return render_template(
            'sales.html',
            sales=sales_data,
            q=q,
            start_date=start_date,
            end_date=end_date,
            **list_context('sales', 'directory.sales', sales_data, sales_has_more, limit),
            **lookup_data()
        )
    except mysql.connector.Error as err:
        flash(f"MySQL Error: {err}", "error")
        return render_template('sales.html', sales=[], q='', start_date='', end_date='', **lookup_data())
    except ValueError as err:
        flash(str(err), "error")
        return redirect(url_for('directory.sales'))

@directory_bp.route('/services', methods=['GET', 'POST'])
@role_required('Service Staff')
def services():
    try:
        if request.method == 'POST':
            action = request.form.get('action')
            if action == 'create':
                require_positive_decimal(request.form.get('cost'), "Total service cost")
                parts = split_csv(request.form.get('parts'))
                part_total_cost = 0
                if request.form.get('part_total_cost'):
                    require_positive_decimal(request.form.get('part_total_cost'), "Total parts cost", allow_zero=True)
                    part_total_cost = float(request.form.get('part_total_cost') or 0)
                if part_total_cost and not parts:
                    raise ValueError("Enter parts used if you enter a total parts cost.")
                part_cost = round(part_total_cost / len(parts), 2) if parts else 0
                conn = get_db_connection()
                cursor = conn.cursor()
                try:
                    cursor.execute(
                        """
                        INSERT INTO Service (customer_id, vehicle_id, user_id, service_type, service_date, cost)
                        VALUES (%s, %s, %s, %s, %s, %s)
                        """,
                        (
                            request.form['customer_id'],
                            request.form['vehicle_id'],
                            request.form['user_id'],
                            request.form['service_type'],
                            request.form['service_date'],
                            request.form['cost']
                        )
                    )
                    service_id = cursor.lastrowid
                    for part_name in parts:
                        cursor.execute(
                            "INSERT INTO ServiceParts (service_id, part_name, part_cost) VALUES (%s, %s, %s)",
                            (service_id, part_name, part_cost)
                        )
                    cursor.execute(
                        "INSERT INTO Accounting (type, amount, transaction_date, department_id, reference_type, reference_id) VALUES ('Service', %s, %s, %s, 'Service', %s)",
                        (request.form['cost'], request.form['service_date'], service_department_id(), service_id)
                    )
                    conn.commit()
                    flash("Service recorded.", "success")
                finally:
                    cursor.close()
                    conn.close()
            elif action == 'update':
                require_positive_decimal(request.form.get('cost'), "Service cost")
                execute_simple(
                    """
                    UPDATE Service
                    SET service_type=%s, service_date=%s, cost=%s
                    WHERE service_id=%s
                    """,
                    (
                        request.form['service_type'],
                        request.form['service_date'],
                        request.form['cost'],
                        request.form['service_id']
                    )
                )
                flash("Service updated.", "success")

        vin = request.values.get('vin', '')
        params = ()
        where = ""
        if vin:
            where = """
            WHERE v.vin LIKE %s OR CAST(v.vehicle_id AS CHAR) LIKE %s
               OR CAST(sv.service_id AS CHAR) LIKE %s OR c.name LIKE %s
               OR v.make LIKE %s OR v.model LIKE %s OR e.name LIKE %s
               OR sv.service_type LIKE %s OR sp.part_name LIKE %s
            """
            like = f"%{vin}%"
            params = (like, like, like, like, like, like, like, like, like)
        limit = page_limit()
        services_data, services_has_more = fetch_limited(
            f"""
            SELECT sv.service_id, c.name AS customer, v.vin, CONCAT(v.year, ' ', v.make, ' ', v.model) AS vehicle,
                   e.name AS technician, sv.service_type, sv.service_date, sv.cost,
                   GROUP_CONCAT(sp.part_name SEPARATOR ', ') AS parts
            FROM Service sv
            JOIN Customer c ON sv.customer_id = c.customer_id
            JOIN Vehicle v ON sv.vehicle_id = v.vehicle_id
            JOIN `User` e ON sv.user_id = e.user_id
            LEFT JOIN ServiceParts sp ON sv.service_id = sp.service_id
            {where}
            GROUP BY sv.service_id, c.name, v.vin, vehicle, e.name, sv.service_type, sv.service_date, sv.cost
            ORDER BY sv.service_date DESC
            """,
            params,
            limit
        )
        return render_template(
            'services.html',
            services=services_data,
            vin=vin,
            **list_context('services', 'directory.services', services_data, services_has_more, limit),
            **lookup_data()
        )
    except mysql.connector.Error as err:
        flash(f"MySQL Error: {err}", "error")
        return render_template('services.html', services=[], vin='', **lookup_data())
    except ValueError as err:
        flash(str(err), "error")
        return redirect(url_for('directory.services'))

@directory_bp.route('/loans', methods=['GET', 'POST'])
@role_required('Finance Staff')
def loans():
    try:
        if request.method == 'POST':
            action = request.form.get('action')
            if action == 'create':
                require_positive_decimal(request.form.get('amount'), "Loan amount")
                require_positive_decimal(request.form.get('interest_rate'), "Interest rate", allow_zero=True)
                require_positive_int(request.form.get('term'), "Loan term")
                require_positive_decimal(request.form.get('monthly_payment'), "Monthly payment")
                approval_status = require_choice(request.form.get('approval_status'), LOAN_STATUSES, "Approval status")
                # Reject if the same vehicle already has an open approved loan.
                existing = fetch_one(
                    "SELECT loan_id FROM Loan WHERE vehicle_id=%s AND approval_status='Approved' LIMIT 1",
                    (request.form['vehicle_id'],)
                )
                if existing and approval_status == 'Approved':
                    raise ValueError("This vehicle already has an approved loan.")
                execute_simple(
                    """
                    INSERT INTO Loan (customer_id, vehicle_id, amount, interest_rate, term, monthly_payment, approval_status)
                    VALUES (%s, %s, %s, %s, %s, %s, %s)
                    """,
                    (
                        request.form['customer_id'],
                        request.form['vehicle_id'],
                        request.form['amount'],
                        request.form['interest_rate'],
                        request.form['term'],
                        request.form['monthly_payment'],
                        approval_status
                    )
                )
                flash("Loan created.", "success")
            elif action == 'payment':
                add_loan_payment()
                flash("Loan payment recorded.", "success")
            elif action == 'update_loan':
                require_positive_decimal(request.form.get('amount'), "Loan amount")
                require_positive_decimal(request.form.get('interest_rate'), "Interest rate", allow_zero=True)
                require_positive_int(request.form.get('term'), "Loan term")
                require_positive_decimal(request.form.get('monthly_payment'), "Monthly payment")
                approval_status = require_choice(request.form.get('approval_status'), LOAN_STATUSES, "Approval status")
                execute_simple(
                    """UPDATE Loan SET approval_status=%s, amount=%s, interest_rate=%s, term=%s, monthly_payment=%s
                       WHERE loan_id=%s""",
                    (
                        approval_status,
                        request.form['amount'],
                        request.form['interest_rate'],
                        request.form['term'],
                        request.form['monthly_payment'],
                        request.form['loan_id']
                    )
                )
                flash("Loan updated.", "success")
            elif action == 'delete_loan':
                execute_simple("DELETE FROM LoanPayment WHERE loan_id=%s", (request.form['loan_id'],))
                execute_simple("DELETE FROM Loan WHERE loan_id=%s", (request.form['loan_id'],))
                flash("Loan deleted.", "success")

        q = request.values.get('q', '')
        params = ()
        where = ""
        if q:
            where = """
            WHERE CAST(l.loan_id AS CHAR) LIKE %s OR c.name LIKE %s OR v.vin LIKE %s
               OR v.make LIKE %s OR v.model LIKE %s OR l.approval_status LIKE %s
               OR CAST(l.amount AS CHAR) LIKE %s OR CAST(l.monthly_payment AS CHAR) LIKE %s
            """
            like = f"%{q}%"
            params = (like, like, like, like, like, like, like, like)
        loan_limit = page_limit('loan_limit')
        payment_limit = page_limit('payment_limit')
        loans_data, loans_has_more = fetch_limited(
            f"""
            SELECT l.loan_id, c.name AS customer, v.vin, CONCAT(v.year, ' ', v.make, ' ', v.model) AS vehicle,
                   l.amount, l.interest_rate, l.term, l.monthly_payment, l.approval_status,
                   l.amount - COALESCE(SUM(lp.amount), 0) AS outstanding_balance
            FROM Loan l
            JOIN Customer c ON l.customer_id = c.customer_id
            JOIN Vehicle v ON l.vehicle_id = v.vehicle_id
            LEFT JOIN LoanPayment lp ON l.loan_id = lp.loan_id
            {where}
            GROUP BY l.loan_id, c.name, v.vin, vehicle, l.amount, l.interest_rate, l.term, l.monthly_payment, l.approval_status
            ORDER BY l.loan_id
            """,
            params,
            loan_limit
        )
        payments, payments_has_more = fetch_limited("SELECT * FROM LoanPayment ORDER BY payment_date DESC", (), payment_limit)
        return render_template(
            'loans.html',
            loans=loans_data,
            payments=payments,
            q=q,
            **list_context('loans', 'directory.loans', loans_data, loans_has_more, loan_limit, 'loan_limit'),
            **list_context('payments', 'directory.loans', payments, payments_has_more, payment_limit, 'payment_limit'),
            **lookup_data()
        )
    except mysql.connector.Error as err:
        flash(f"MySQL Error: {err}", "error")
        return render_template('loans.html', loans=[], payments=[], q='', **lookup_data())
    except ValueError as err:
        flash(str(err), "error")
        return redirect(url_for('directory.loans'))

@directory_bp.route('/accounting', methods=['GET', 'POST'])
@role_required('Accountant')
def accounting():
    try:
        if request.method == 'POST':
            transaction_type = require_choice(request.form.get('type'), ACCOUNTING_TYPES, "Transaction type")
            require_positive_decimal(request.form.get('amount'), "Amount")
            # Manual ledger entries have no source row; reference columns are NULL.
            execute_simple(
                "INSERT INTO Accounting (type, amount, transaction_date, department_id, reference_type, reference_id) VALUES (%s, %s, %s, %s, NULL, NULL)",
                (
                    transaction_type,
                    request.form['amount'],
                    request.form['transaction_date'],
                    request.form['department_id']
                )
            )
            flash("Accounting entry recorded.", "success")
        q = request.values.get('q', '')
        params = ()
        where = ""
        if q:
            where = """
            WHERE CAST(a.transaction_id AS CHAR) LIKE %s OR a.type LIKE %s
               OR d.name LIKE %s OR CAST(a.amount AS CHAR) LIKE %s
               OR CAST(a.transaction_date AS CHAR) LIKE %s
            """
            like = f"%{q}%"
            params = (like, like, like, like, like)
        limit = page_limit()
        rows, rows_has_more = fetch_limited(
            f"""
            SELECT a.transaction_id, a.type, a.amount, a.transaction_date, d.name AS department
            FROM Accounting a
            LEFT JOIN Department d ON a.department_id = d.department_id
            {where}
            ORDER BY a.transaction_date DESC, a.transaction_id DESC
            """,
            params,
            limit
        )
        return render_template(
            'accounting.html',
            rows=rows,
            q=q,
            departments=fetch_all("SELECT * FROM Department ORDER BY name"),
            **list_context('accounting', 'directory.accounting', rows, rows_has_more, limit)
        )
    except mysql.connector.Error as err:
        flash(f"MySQL Error: {err}", "error")
        return render_template('accounting.html', rows=[], q='', departments=[])
    except ValueError as err:
        flash(str(err), "error")
        return redirect(url_for('directory.accounting'))

@directory_bp.route('/admin/users', methods=['GET', 'POST'])
@role_required('Administrator')
def admin_users():
    try:
        if request.method == 'POST':
            action = request.form.get('action')
            if action == 'create':
                execute_simple(
                    """
                    INSERT INTO `User` (username, password, name, address, email, department_id, role_id, active)
                    VALUES (%s, %s, %s, %s, %s, %s, %s, TRUE)
                    """,
                    (
                        request.form['username'],
                        generate_password_hash(request.form['password'], method='pbkdf2:sha256'),
                        request.form.get('name'),
                        request.form.get('address'),
                        request.form.get('email'),
                        request.form.get('department_id') or None,
                        request.form['role_id']
                    )
                )
                flash("User created.", "success")
            elif action == 'update':
                execute_simple(
                    """
                    UPDATE `User`
                    SET name=%s, address=%s, email=%s, department_id=%s, role_id=%s, active=%s
                    WHERE user_id=%s
                    """,
                    (
                        request.form.get('name'),
                        request.form.get('address'),
                        request.form.get('email'),
                        request.form.get('department_id') or None,
                        request.form['role_id'],
                        1 if request.form.get('active') else 0,
                        request.form['user_id']
                    )
                )
                flash("User updated.", "success")
        q = request.values.get('q', '')
        where = ""
        params = ()
        if q:
            where = """
            WHERE CAST(u.user_id AS CHAR) LIKE %s OR u.username LIKE %s
               OR u.name LIKE %s OR u.email LIKE %s OR u.address LIKE %s
               OR d.name LIKE %s OR r.role_name LIKE %s
               OR (%s IN ('active', 'enabled') AND u.active = TRUE)
               OR (%s IN ('inactive', 'disabled') AND u.active = FALSE)
            """
            like = f"%{q}%"
            q_status = q.strip().lower()
            params = (like, like, like, like, like, like, like, q_status, q_status)
        limit = page_limit()
        users, users_has_more = fetch_limited(
            f"""
            SELECT u.user_id, u.username, u.name, u.address, u.email, u.department_id, d.name AS department,
                   r.role_name, u.active
            FROM `User` u
            JOIN Role r ON u.role_id = r.role_id
            LEFT JOIN Department d ON u.department_id = d.department_id
            {where}
            ORDER BY u.user_id
            """,
            params,
            limit
        )
        return render_template(
            'admin_users.html',
            users=users,
            q=q,
            roles=fetch_all("SELECT * FROM Role ORDER BY role_name"),
            departments=fetch_all("SELECT * FROM Department WHERE active=TRUE ORDER BY name"),
            **list_context('users', 'directory.admin_users', users, users_has_more, limit)
        )
    except mysql.connector.Error as err:
        flash(f"MySQL Error: {err}", "error")
        return render_template('admin_users.html', users=[], roles=[], departments=[], q='')

@directory_bp.route('/admin/divisions', methods=['GET', 'POST'])
@role_required('Administrator')
def admin_divisions():
    try:
        if request.method == 'POST':
            action = request.form.get('action')
            if action == 'create':
                execute_simple("INSERT INTO Division (name) VALUES (%s)", (request.form['name'],))
                flash("Division added.", "success")
            elif action == 'update':
                execute_simple("UPDATE Division SET name=%s WHERE division_id=%s", (request.form['name'], request.form['division_id']))
                flash("Division updated.", "success")
            elif action == 'remove':
                # Refuse the delete if any department still references this
                # division, instead of letting MySQL surface a raw FK error.
                division_id = request.form['division_id']
                dependent = fetch_one(
                    "SELECT COUNT(*) AS n FROM Department WHERE division_id=%s",
                    (division_id,)
                )
                if dependent and dependent['n']:
                    raise ValueError(
                        "Reassign or remove this division's departments before deleting it."
                    )
                execute_simple("DELETE FROM Division WHERE division_id=%s", (division_id,))
                flash("Division removed.", "success")
        q = request.values.get('q', '')
        where = "WHERE name LIKE %s OR CAST(division_id AS CHAR) LIKE %s" if q else ""
        params = (f"%{q}%", f"%{q}%") if q else ()
        limit = page_limit()
        divisions, divisions_has_more = fetch_limited(f"SELECT * FROM Division {where} ORDER BY name", params, limit)
        return render_template(
            'admin_divisions.html',
            divisions=divisions,
            q=q,
            **list_context('divisions', 'directory.admin_divisions', divisions, divisions_has_more, limit)
        )
    except mysql.connector.Error as err:
        flash(f"MySQL Error: {err}", "error")
        return render_template('admin_divisions.html', divisions=[], q='')
    except ValueError as err:
        flash(str(err), "error")
        return redirect(url_for('directory.admin_divisions'))

@directory_bp.route('/admin/departments', methods=['GET', 'POST'])
@role_required('Administrator')
def admin_departments():
    try:
        if request.method == 'POST':
            action = request.form.get('action')
            if action == 'create':
                execute_simple(
                    "INSERT INTO Department (name, division_id, active) VALUES (%s, %s, TRUE)",
                    (request.form['name'], request.form['division_id'])
                )
                flash("Department added.", "success")
            elif action == 'update':
                execute_simple(
                    "UPDATE Department SET name=%s, division_id=%s, active=%s WHERE department_id=%s",
                    (
                        request.form['name'],
                        request.form['division_id'],
                        1 if request.form.get('active') else 0,
                        request.form['department_id']
                    )
                )
                flash("Department updated.", "success")
        q = request.values.get('q', '')
        where = ""
        params = ()
        if q:
            where = """
            WHERE d.name LIKE %s OR v.name LIKE %s
               OR CAST(d.department_id AS CHAR) LIKE %s
               OR CAST(d.division_id AS CHAR) LIKE %s
               OR (%s IN ('active', 'enabled') AND d.active = TRUE)
               OR (%s IN ('inactive', 'disabled') AND d.active = FALSE)
            """
            like = f"%{q}%"
            q_status = q.strip().lower()
            params = (like, like, like, like, q_status, q_status)
        limit = page_limit()
        departments, departments_has_more = fetch_limited(
            f"""
            SELECT d.department_id, d.name, d.active, d.division_id, v.name AS division
            FROM Department d
            JOIN Division v ON d.division_id = v.division_id
            {where}
            ORDER BY d.name
            """,
            params,
            limit
        )
        return render_template(
            'admin_departments.html',
            departments=departments,
            divisions=fetch_all("SELECT * FROM Division ORDER BY name"),
            q=q,
            **list_context('departments', 'directory.admin_departments', departments, departments_has_more, limit)
        )
    except mysql.connector.Error as err:
        flash(f"MySQL Error: {err}", "error")
        return render_template('admin_departments.html', departments=[], divisions=[], q='')

@directory_bp.route('/reports')
@login_required
def reports():
    # Per requirement 9 ("authorized users"), the reports view is open to any
    # logged-in staff member; per-role report scoping is left for a future
    # iteration if stakeholders ask for it.
    data = {}
    current_role = request.args.get('role', '')
    try:
        data['sales_totals'] = fetch_all("SELECT COUNT(*) AS vehicles_sold, COALESCE(SUM(sale_price), 0) AS revenue FROM Sales")
        data['sales_by_department'] = fetch_all(
            """
            SELECT d.name AS department, COUNT(*) AS vehicles_sold, SUM(s.sale_price) AS revenue
            FROM Sales s
            JOIN Department d ON s.department_id = d.department_id
            GROUP BY d.name
            """
        )
        data['sales_by_month'] = fetch_all(
            """
            SELECT DATE_FORMAT(sale_date, '%Y-%m') AS sale_month, COUNT(*) AS vehicles_sold, SUM(sale_price) AS revenue
            FROM Sales
            GROUP BY DATE_FORMAT(sale_date, '%Y-%m')
            ORDER BY sale_month
            """
        )
        data['service_totals'] = fetch_all("SELECT COUNT(*) AS service_count, COALESCE(SUM(cost), 0) AS service_revenue FROM Service")
        data['service_types'] = fetch_all("SELECT service_type, COUNT(*) AS count FROM Service GROUP BY service_type ORDER BY count DESC")
        data['loan_statuses'] = fetch_all("SELECT approval_status, COUNT(*) AS count FROM Loan GROUP BY approval_status")
        loan_balance_limit = page_limit('loan_balance_limit')
        data['loan_balances'], loan_balances_has_more = fetch_limited(
            """
            SELECT l.loan_id, c.name AS customer, l.amount - COALESCE(SUM(lp.amount), 0) AS outstanding_balance
            FROM Loan l
            JOIN Customer c ON l.customer_id = c.customer_id
            LEFT JOIN LoanPayment lp ON l.loan_id = lp.loan_id
            GROUP BY l.loan_id, c.name, l.amount
            ORDER BY l.loan_id
            """,
            (),
            loan_balance_limit
        )
        data['accounting_by_type'] = fetch_all("SELECT type, SUM(amount) AS total FROM Accounting GROUP BY type")
        data['accounting_by_department'] = fetch_all(
            """
            SELECT d.name AS department, SUM(a.amount) AS total
            FROM Accounting a
            LEFT JOIN Department d ON a.department_id = d.department_id
            GROUP BY d.name
            """
        )
    except mysql.connector.Error as err:
        flash(f"MySQL Error: {err}", "error")
        loan_balances_has_more = False
        loan_balance_limit = PAGE_SIZE
    return render_template(
        'reports.html',
        data=data,
        current_role=current_role,
        **list_context('loan_balances', 'directory.reports', data.get('loan_balances', []), loan_balances_has_more, loan_balance_limit, 'loan_balance_limit')
    )

def split_csv(value):
    return [item.strip() for item in (value or '').split(',') if item.strip()]

def sales_or_admin():
    return session.get('role_name') in ('Sales Staff', 'Administrator')

def vehicle_form_values():
    vin = normalize_vehicle_vin(request.form.get('vin'))
    require_positive_int(request.form.get('year'), "Year", min_value=1900, max_value=2030)
    if request.form.get('price'):
        require_positive_decimal(request.form.get('price'), "Price")
    if request.form.get('mileage'):
        require_positive_int(request.form.get('mileage'), "Mileage", allow_zero=True)
    return (
        request.form.get('make'),
        request.form.get('model'),
        request.form.get('year'),
        vin,
        request.form.get('price'),
        request.form.get('mileage'),
        require_choice(request.form.get('condition_type'), VEHICLE_CONDITIONS, "Vehicle condition"),
        require_choice(request.form.get('status'), VEHICLE_STATUSES, "Vehicle status")
    )

def execute_simple(query, params=()):
    conn = get_db_connection()
    cursor = conn.cursor()
    try:
        cursor.execute(query, params)
        conn.commit()
        return cursor.lastrowid
    finally:
        cursor.close()
        conn.close()

def lookup_filter_sql(value, columns, extra_where=None):
    where_parts = list(extra_where or [])
    params = []
    if value:
        like = f"%{value}%"
        where_parts.append("(" + " OR ".join(f"{column} LIKE %s" for column in columns) + ")")
        params.extend([like] * len(columns))
    where_sql = "WHERE " + " AND ".join(where_parts) if where_parts else ""
    return where_sql, tuple(params)

def lookup_data():
    customer_lookup = request.values.get('customer_lookup', '')
    vehicle_lookup = request.values.get('vehicle_lookup', '')
    available_vehicle_lookup = request.values.get('available_vehicle_lookup', vehicle_lookup)
    customer_where = ""
    customer_params = ()
    if customer_lookup:
        customer_digits = ''.join(ch for ch in customer_lookup if ch.isdigit())
        customer_like = f"%{customer_lookup}%"
        phone_like = f"%{customer_digits}%" if customer_digits else "__no_phone_match__"
        customer_where = """
        WHERE c.name LIKE %s OR c.email LIKE %s OR CAST(c.customer_id AS CHAR) LIKE %s
           OR cp.phone LIKE %s
        """
        customer_params = (customer_like, customer_like, customer_like, phone_like)
    vehicle_where, vehicle_params = lookup_filter_sql(vehicle_lookup, ('vin', 'make', 'model'))
    available_vehicle_where, available_vehicle_params = lookup_filter_sql(
        available_vehicle_lookup,
        ('vin', 'make', 'model'),
        ["status='Available'"]
    )
    customers, _ = fetch_limited(
        f"""
        SELECT c.customer_id, c.name, c.email, GROUP_CONCAT(cp.phone SEPARATOR ', ') AS phones
        FROM Customer c
        LEFT JOIN CustomerPhone cp ON c.customer_id = cp.customer_id
        {customer_where}
        GROUP BY c.customer_id, c.name, c.email
        ORDER BY c.name
        """,
        customer_params,
        PAGE_SIZE
    )
    vehicles, _ = fetch_limited(
        f"SELECT vehicle_id, vin, make, model, year, status FROM Vehicle {vehicle_where} ORDER BY vehicle_id",
        vehicle_params,
        PAGE_SIZE
    )
    available_vehicles, _ = fetch_limited(
        f"SELECT vehicle_id, vin, make, model, year FROM Vehicle {available_vehicle_where} ORDER BY vehicle_id",
        available_vehicle_params,
        PAGE_SIZE
    )
    return {
        'customers': customers,
        'vehicles': vehicles,
        'available_vehicles': available_vehicles,
        'customer_lookup': customer_lookup,
        'vehicle_lookup': vehicle_lookup,
        'available_vehicle_lookup': available_vehicle_lookup,
        'employees': fetch_all("SELECT user_id, name FROM `User` WHERE active=TRUE ORDER BY name"),
        'sales_employees': fetch_all("SELECT u.user_id, u.name FROM `User` u JOIN Role r ON u.role_id = r.role_id WHERE r.role_name='Sales Staff' AND u.active=TRUE ORDER BY u.name"),
        'service_employees': fetch_all("SELECT u.user_id, u.name FROM `User` u JOIN Role r ON u.role_id = r.role_id WHERE r.role_name='Service Staff' AND u.active=TRUE ORDER BY u.name"),
        'sales_departments': fetch_all("""SELECT d.department_id, d.name FROM Department d
            JOIN Division dv ON d.division_id = dv.division_id
            WHERE dv.name = 'Sales' AND d.active = TRUE ORDER BY d.name"""),
        'departments': fetch_all("SELECT department_id, name FROM Department WHERE active=TRUE ORDER BY name")
    }

@directory_bp.route('/api/choices')
@login_required
def api_choices():
    choice_type = request.args.get('type', '')
    q = request.args.get('q', '').strip()
    like = f"%{q}%"
    q_digits = ''.join(ch for ch in q if ch.isdigit())
    digit_like = f"%{q_digits}%" if q_digits else "__no_digit_match__"

    try:
        if choice_type == 'customers':
            rows = fetch_all(
                """
                SELECT c.customer_id AS id, c.name AS title, c.email, c.address,
                       GROUP_CONCAT(cp.phone SEPARATOR ', ') AS phones
                FROM Customer c
                LEFT JOIN CustomerPhone cp ON c.customer_id = cp.customer_id
                WHERE %s = '' OR c.name LIKE %s OR c.email LIKE %s
                   OR CAST(c.customer_id AS CHAR) LIKE %s OR cp.phone LIKE %s
                GROUP BY c.customer_id, c.name, c.email
                ORDER BY c.name
                LIMIT %s
                """,
                (q, like, like, like, digit_like, CHOICE_LIMIT)
            )
            return jsonify([
                {
                    'value': row['id'],
                    'title': row['title'],
                    'subtitle': row.get('phones') or row.get('email') or f"Customer ID {row['id']}",
                    'email': row.get('email') or '',
                    'phones': row.get('phones') or '',
                    'address': row.get('address') or '',
                    'filterText': f"{row['title']} {row.get('email') or ''} {row.get('phones') or ''} {row['id']}"
                }
                for row in rows
            ])

        if choice_type in ('vehicles', 'available_vehicles'):
            available_only = choice_type == 'available_vehicles'
            availability_sql = "AND status = 'Available'" if available_only else ""
            rows = fetch_all(
                f"""
                SELECT vehicle_id AS id, vin, make, model, year, status
                FROM Vehicle
                WHERE (%s = '' OR vin LIKE %s OR make LIKE %s OR model LIKE %s
                   OR status LIKE %s OR CAST(vehicle_id AS CHAR) LIKE %s
                   OR CAST(year AS CHAR) LIKE %s)
                {availability_sql}
                ORDER BY vehicle_id
                LIMIT %s
                """,
                (q, like, like, like, like, like, like, CHOICE_LIMIT)
            )
            return jsonify([
                {
                    'value': row['id'],
                    'title': f"{row.get('year') or ''} {row.get('make') or ''} {row.get('model') or ''}".strip(),
                    'subtitle': f"{row.get('vin') or ''}{' · ' + row['status'] if row.get('status') else ''}",
                    'filterText': f"{row.get('vin') or ''} {row.get('year') or ''} {row.get('make') or ''} {row.get('model') or ''} {row.get('status') or ''} {row['id']}"
                }
                for row in rows
            ])

        if choice_type in ('sales_employees', 'service_employees', 'employees'):
            role_filter = {
                'sales_employees': "AND r.role_name = 'Sales Staff'",
                'service_employees': "AND r.role_name = 'Service Staff'",
                'employees': ''
            }[choice_type]
            rows = fetch_all(
                f"""
                SELECT u.user_id AS id, u.name AS title, r.role_name, d.name AS department
                FROM `User` u
                JOIN Role r ON u.role_id = r.role_id
                LEFT JOIN Department d ON u.department_id = d.department_id
                WHERE u.active = TRUE
                  {role_filter}
                  AND (%s = '' OR u.name LIKE %s OR u.username LIKE %s OR r.role_name LIKE %s
                       OR d.name LIKE %s OR CAST(u.user_id AS CHAR) LIKE %s)
                ORDER BY u.name
                LIMIT %s
                """,
                (q, like, like, like, like, like, CHOICE_LIMIT)
            )
            return jsonify([
                {
                    'value': row['id'],
                    'title': row['title'],
                    'subtitle': f"{row['role_name']}{' · ' + row['department'] if row.get('department') else ''}",
                    'filterText': f"{row['title']} {row['role_name']} {row.get('department') or ''} {row['id']}"
                }
                for row in rows
            ])

        if choice_type == 'loans':
            rows = fetch_all(
                """
                SELECT l.loan_id AS id, c.name AS customer, v.vin,
                       CONCAT(v.year, ' ', v.make, ' ', v.model) AS vehicle,
                       l.approval_status,
                       l.amount - COALESCE(SUM(lp.amount), 0) AS outstanding_balance
                FROM Loan l
                JOIN Customer c ON l.customer_id = c.customer_id
                JOIN Vehicle v ON l.vehicle_id = v.vehicle_id
                LEFT JOIN LoanPayment lp ON l.loan_id = lp.loan_id
                WHERE %s = '' OR CAST(l.loan_id AS CHAR) LIKE %s OR c.name LIKE %s
                   OR v.vin LIKE %s OR v.make LIKE %s OR v.model LIKE %s
                   OR l.approval_status LIKE %s
                GROUP BY l.loan_id, c.name, v.vin, vehicle, l.approval_status, l.amount
                ORDER BY l.loan_id
                LIMIT %s
                """,
                (q, like, like, like, like, like, like, CHOICE_LIMIT)
            )
            return jsonify([
                {
                    'value': row['id'],
                    'title': row['customer'],
                    'subtitle': f"Loan {row['id']} · Balance {row['outstanding_balance']}",
                    'filterText': f"{row['id']} {row['customer']} {row['vin']} {row['vehicle']} {row['approval_status']} {row['outstanding_balance']}"
                }
                for row in rows
            ])
    except mysql.connector.Error as err:
        return jsonify({'error': str(err)}), 500

    return jsonify([])

def add_loan_payment():
    # Validate inputs before opening a connection so a bad form does not leak.
    loan_id = request.form['loan_id']
    payment_amount = float(request.form['payment_amount'])
    if payment_amount <= 0:
        raise ValueError("Payment amount must be greater than zero.")
    payment_method = require_choice(request.form.get('payment_method'), LOAN_PAYMENT_METHODS, "Loan payment method")
    conn = get_db_connection()
    cursor = conn.cursor(dictionary=True)
    try:
        cursor.execute(
            """
            SELECT l.approval_status,
                   l.amount - COALESCE(SUM(lp.amount), 0) AS balance
            FROM Loan l
            LEFT JOIN LoanPayment lp ON l.loan_id = lp.loan_id
            WHERE l.loan_id = %s
            GROUP BY l.loan_id, l.approval_status, l.amount
            """,
            (loan_id,)
        )
        row = cursor.fetchone()
        if not row:
            raise ValueError("Select a valid loan before recording a payment.")
        if row['approval_status'] != 'Approved':
            raise ValueError(
                f"Cannot record a payment on a {row['approval_status']} loan. "
                "Only approved loans accept payments."
            )
        balance = float(row['balance'])
        if payment_amount > balance + 0.005:
            raise ValueError(
                f"Payment ${payment_amount:.2f} exceeds outstanding balance ${balance:.2f}."
            )
        cursor.execute(
            "INSERT INTO LoanPayment (loan_id, payment_date, amount, payment_method) VALUES (%s, %s, %s, %s)",
            (loan_id, request.form['payment_date'], payment_amount, payment_method)
        )
        payment_id = cursor.lastrowid
        cursor.execute(
            "INSERT INTO Accounting (type, amount, transaction_date, department_id, reference_type, reference_id) VALUES ('Loan', %s, %s, %s, 'LoanPayment', %s)",
            (payment_amount, request.form['payment_date'], finance_department_id(), payment_id)
        )
        # Flip the loan to Paid when the balance reaches zero so finance staff
        # see closed loans separately from active ones.
        if balance - payment_amount <= 0.005:
            cursor.execute(
                "UPDATE Loan SET approval_status='Paid' WHERE loan_id=%s",
                (loan_id,)
            )
        conn.commit()
    finally:
        cursor.close()
        conn.close()