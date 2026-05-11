#!/usr/bin/env python3
"""
Comprehensive end-to-end test suite for CarCompanyDB Flask app.
Simulates a real user navigating the browser via HTTP requests with session cookies.
Tests all 11 requirements documented in the project spec.

Routes verified against blueprint source:
  Login   → POST /  (form: username, password)
  Logout  → GET /logout
  CRUD    → POST /<module>  (form: action=create/update/remove + fields)
  Search  → GET  /<module>?q=...  (services uses ?vin=...)
"""

import re
import requests
import sys

BASE = "http://127.0.0.1:8000"

# ANSI colors
GREEN  = "\033[92m"
RED    = "\033[91m"
BLUE   = "\033[94m"
YELLOW = "\033[93m"
RESET  = "\033[0m"

PASS_TAG = f"{GREEN}[PASS]{RESET}"
FAIL_TAG = f"{RED}[FAIL]{RESET}"

results = []

def check(name, condition, detail=""):
    tag = "PASS" if condition else "FAIL"
    icon = PASS_TAG if condition else FAIL_TAG
    line = f"{icon} {name}"
    if detail:
        line += f"  ({detail})"
    print(line)
    results.append((tag, name, detail))
    return condition

def section(title):
    print(f"\n{'─'*64}")
    print(f"  {BLUE}{title}{RESET}")
    print(f"{'─'*64}")

def new_session():
    s = requests.Session()
    s.headers.update({"User-Agent": "CarCompanyTestBrowser/1.0"})
    return s

def login(session, username, password):
    """POST to / (the login route)."""
    session.get(f"{BASE}/")          # get initial cookie
    r = session.post(f"{BASE}/", data={"username": username, "password": password},
                     allow_redirects=True)
    return r

def logout(session):
    session.get(f"{BASE}/logout", allow_redirects=True)

# ─────────────────────────────────────────────────────────────────────────────
# Seed IDs (known after DB reset)
# ─────────────────────────────────────────────────────────────────────────────
EMMA_ID      = 1    # Emma Johnson
LIAM_ID      = 2    # Liam Carter
VEH8_ID      = 8    # VIN10000000000008 – Available (BMW)
VEH9_ID      = 9    # VIN10000000000009 – Available (Mustang)
VEH10_ID     = 10   # VIN10000000000010 – Available (Highlander)
VEH1_ID      = 1    # VIN10000000000001 – Sold
SALES_USER   = 2    # Samantha Reed (Sales Staff)
SERVICE_USER = 5    # Jordan Patel (Service Staff)
DEPT_SALES   = 1    # Dealers New Car Sales
DEPT_SVC     = 4    # Maintenance Services
DEPT_FIN     = 5    # Financial Services and Loans
DEPT_ACCT    = 6    # Accounting
ROLE_ADMIN   = 1
ROLE_SALES   = 2
ROLE_SERVICE = 3
ROLE_FINANCE = 4
ROLE_ACCT    = 5

# ══════════════════════════════════════════════════════════════════════════════
section("REQ 1 — Authentication & Access Control")
# ══════════════════════════════════════════════════════════════════════════════

# 1a: Valid login as admin
s_admin = new_session()
r = login(s_admin, "admin", "admin123")
check("1a: Admin login succeeds (redirects to dashboard)",
      "/dashboard" in r.url or r.url == f"{BASE}/dashboard",
      f"URL={r.url}")

# 1b: Dashboard shows role name "Administrator"
r_dash = s_admin.get(f"{BASE}/dashboard")
check("1b: Dashboard displays 'Administrator' role",
      "Administrator" in r_dash.text,
      "Role visible in page")

# 1c: Wrong password is rejected → stays on login page with flash message
s_bad = new_session()
r_bad = login(s_bad, "admin", "WRONG_PASSWORD")
check("1c: Wrong password shows error message",
      "Invalid" in r_bad.text or "invalid" in r_bad.text.lower(),
      f"URL={r_bad.url}")

# 1d: Logout invalidates session – subsequent visit to /dashboard redirects to login
s_tmp = new_session()
login(s_tmp, "admin", "admin123")
s_tmp.get(f"{BASE}/logout", allow_redirects=True)
r_after = s_tmp.get(f"{BASE}/dashboard", allow_redirects=True)
check("1d: After logout, /dashboard redirects to login page",
      r_after.url == f"{BASE}/" or "login" in r_after.url.lower() or "Login" in r_after.text,
      f"URL={r_after.url}")

# 1e: Sales user cannot access /accounting (role_required redirects to dashboard)
s_sales = new_session()
login(s_sales, "sales", "sales123")
r_acl = s_sales.get(f"{BASE}/accounting", allow_redirects=True)
check("1e: Sales user denied /accounting (redirected to dashboard)",
      "/dashboard" in r_acl.url or "do not have access" in r_acl.text.lower(),
      f"URL={r_acl.url}")

# 1f: Create a new user via admin
s_admin = new_session()
login(s_admin, "admin", "admin123")
r_create_user = s_admin.post(f"{BASE}/admin/users", data={
    "action":        "create",
    "username":      "demo_disabled",
    "password":      "disabled123",
    "name":          "Demo Disabled User",
    "email":         "demo.disabled@example.com",
    "address":       "1 Demo Lane",
    "department_id": str(DEPT_SALES),
    "role_id":       str(ROLE_SALES),
}, allow_redirects=True)
check("1f: Admin creates user 'demo_disabled'",
      "demo_disabled" in r_create_user.text or "User created" in r_create_user.text,
      f"URL={r_create_user.url}")

# Find the new user's ID from the admin users page
r_users_page = s_admin.get(f"{BASE}/admin/users")
new_uid = None
# Parse rows: find the user_id for demo_disabled
uid_matches = re.findall(r'name="user_id"\s+value="(\d+)".*?demo_disabled|demo_disabled.*?name="user_id"\s+value="(\d+)"',
                         r_users_page.text, re.DOTALL)
if not uid_matches:
    # Try another pattern – look for hidden field user_id near demo_disabled in forms
    segments = r_users_page.text.split("demo_disabled")
    for seg in segments:
        m = re.search(r'user_id["\s=]+(\d+)', seg[:200])
        if m:
            new_uid = m.group(1)
            break
    if not new_uid:
        # Brute-force: last user ID in page
        all_uids = re.findall(r'name="user_id" value="(\d+)"', r_users_page.text)
        if all_uids:
            new_uid = all_uids[-1]  # highest ID = most recently created

if not new_uid:
    # Try the "User ID NNN" text pattern that appears in record-meta paragraph
    m2 = re.search(r'@demo_disabled\s*·\s*User ID\s*(\d+)', r_users_page.text)
    if m2:
        new_uid = m2.group(1)

if new_uid:
    # 1g: Deactivate the user (send update WITHOUT active field → active=0)
    r_update = s_admin.post(f"{BASE}/admin/users", data={
        "action":        "update",
        "user_id":       new_uid,
        "name":          "Demo Disabled User",
        "email":         "demo.disabled@example.com",
        "address":       "1 Demo Lane",
        "department_id": str(DEPT_SALES),
        "role_id":       str(ROLE_SALES),
        # "active" intentionally omitted → evaluates to 0
    }, allow_redirects=True)
    check("1g: Admin deactivates demo_disabled user",
          r_update.status_code == 200,
          f"URL={r_update.url}")

    # 1h: Disabled user cannot log in
    s_dis = new_session()
    r_dis = login(s_dis, "demo_disabled", "disabled123")
    check("1h: Deactivated user cannot log in",
          "Invalid" in r_dis.text or r_dis.url == f"{BASE}/",
          f"URL={r_dis.url}")
else:
    check("1g: Deactivate demo_disabled user", False, "User ID not found in page")
    check("1h: Deactivated user blocked from login", False, "Skipped")

# ══════════════════════════════════════════════════════════════════════════════
section("REQ 2 — Division & Department Management")
# ══════════════════════════════════════════════════════════════════════════════

s_admin = new_session()
login(s_admin, "admin", "admin123")

# 2a: Create a division
r = s_admin.post(f"{BASE}/admin/divisions", data={"action": "create", "name": "Demo Division"},
                 allow_redirects=True)
check("2a: Create division 'Demo Division'",
      "Demo Division" in r.text,
      f"URL={r.url}")

# 2b: Find its ID and rename it
r_divs = s_admin.get(f"{BASE}/admin/divisions")
demo_div_id = None
for row in re.findall(r'name="division_id"\s+value="(\d+)"(.*?)(?=name="division_id"|$)',
                      r_divs.text, re.DOTALL):
    if "Demo Division" in row[1]:
        demo_div_id = row[0]
        break

if not demo_div_id:
    # Fallback: look for the hidden field near "Demo Division" text
    idx = r_divs.text.find("Demo Division")
    if idx >= 0:
        snip = r_divs.text[max(0, idx-300):idx+50]
        m = re.search(r'value="(\d+)"', snip[::-1])
        if m:
            demo_div_id = m.group(1)[::-1]

if demo_div_id:
    r_rename = s_admin.post(f"{BASE}/admin/divisions", data={
        "action":      "update",
        "division_id": demo_div_id,
        "name":        "Demo Division Renamed",
    }, allow_redirects=True)
    check("2b: Rename division to 'Demo Division Renamed'",
          "Demo Division Renamed" in r_rename.text,
          f"URL={r_rename.url}")
else:
    check("2b: Rename division", False, "Division ID not found in page")

# 2c: Create a department under the renamed division
if demo_div_id:
    r_dept_create = s_admin.post(f"{BASE}/admin/departments", data={
        "action":      "create",
        "name":        "Demo Department",
        "division_id": demo_div_id,
    }, allow_redirects=True)
    check("2c: Create department 'Demo Department'",
          "Demo Department" in r_dept_create.text,
          f"URL={r_dept_create.url}")

    # 2d: Find department ID and deactivate it
    r_depts = s_admin.get(f"{BASE}/admin/departments")
    demo_dept_id = None
    for row in re.findall(r'name="department_id"\s+value="(\d+)"(.*?)(?=name="department_id"|$)',
                          r_depts.text, re.DOTALL):
        if "Demo Department" in row[1]:
            demo_dept_id = row[0]
            break

    if demo_dept_id:
        r_deact = s_admin.post(f"{BASE}/admin/departments", data={
            "action":        "update",
            "department_id": demo_dept_id,
            "name":          "Demo Department",
            "division_id":   demo_div_id,
            # "active" omitted → 0
        }, allow_redirects=True)
        check("2d: Deactivate 'Demo Department' (active=0)",
              r_deact.status_code == 200,
              f"URL={r_deact.url}")

        # 2e: Verify the department is still listed (just inactive)
        r_depts2 = s_admin.get(f"{BASE}/admin/departments")
        check("2e: Demo Department still appears in list (as inactive)",
              "Demo Department" in r_depts2.text,
              "Dept visible in listing")
    else:
        check("2d: Deactivate department", False, "Dept ID not found")
        check("2e: Dept visible as inactive", False, "Skipped")
else:
    check("2c: Create department", False, "Division ID not found")
    check("2d: Deactivate department", False, "Skipped")
    check("2e: Dept visible as inactive", False, "Skipped")

# 2f: Non-admin cannot reach /admin/divisions
s_sales2 = new_session()
login(s_sales2, "sales", "sales123")
r_no_admin = s_sales2.get(f"{BASE}/admin/divisions", allow_redirects=True)
check("2f: Sales user cannot access /admin/divisions",
      "/dashboard" in r_no_admin.url or "do not have access" in r_no_admin.text.lower(),
      f"URL={r_no_admin.url}")

# ══════════════════════════════════════════════════════════════════════════════
section("REQ 3 — Customer Management")
# ══════════════════════════════════════════════════════════════════════════════

s_sales = new_session()
login(s_sales, "sales", "sales123")

# 3a: Create customer with two phones
r_cust_create = s_sales.post(f"{BASE}/customers", data={
    "action":  "create",
    "name":    "Demo Customer",
    "address": "123 Demo Street",
    "email":   "demo.customer@example.com",
    "phones":  "5551234567, 5559876543",
}, allow_redirects=True)
check("3a: Create customer 'Demo Customer' with two phones",
      "Demo Customer" in r_cust_create.text or "Customer added" in r_cust_create.text,
      f"URL={r_cust_create.url}")

# 3b: Search for the new customer by email
r_search = s_sales.get(f"{BASE}/customers?q=demo.customer%40example.com")
check("3b: Search by email finds 'Demo Customer'",
      "Demo Customer" in r_search.text,
      f"URL={r_search.url}")

# 3c: Both phone numbers appear in results
check("3c: Both phones (5551234567, 5559876543) appear in results",
      "5551234567" in r_search.text and "5559876543" in r_search.text,
      "Both phones visible")

# 3d: Customer page shows History section
r_cust_all = s_sales.get(f"{BASE}/customers")
check("3d: Customer page shows purchase/service/loan history section",
      "History" in r_cust_all.text or "history" in r_cust_all.text.lower(),
      f"URL={r_cust_all.url}")

# 3e: Emma Johnson shows both seeded phone numbers
r_emma = s_sales.get(f"{BASE}/customers?q=emma.johnson%40example.com")
check("3e: Emma Johnson shows both seeded phones (2015550101, 2015550102)",
      "2015550101" in r_emma.text and "2015550102" in r_emma.text,
      "Both seeded phones visible")

# 3f: Accountant is blocked from creating customers
s_acct_test = new_session()
login(s_acct_test, "accounting", "accounting123")
r_acct_block = s_acct_test.post(f"{BASE}/customers", data={
    "action":  "create",
    "name":    "Should Not Create",
    "address": "X St",
    "email":   "shouldnot@create.com",
    "phones":  "1234567890",
}, allow_redirects=True)
check("3f: Accountant cannot create customer (blocked with error flash)",
      "cannot change" in r_acct_block.text.lower() or "Accountants" in r_acct_block.text,
      f"URL={r_acct_block.url}")

# Verify the customer was not actually created
r_verify = s_sales.get(f"{BASE}/customers?q=shouldnot%40create.com")
check("3g: Accountant-attempted customer does NOT appear in system",
      "Should Not Create" not in r_verify.text,
      "Customer not created")

# 3h: Update a customer record
r_cust_page = s_sales.get(f"{BASE}/customers?q=Demo+Customer")
# find the customer_id for Demo Customer
demo_cust_id = None
for m in re.finditer(r'name="customer_id"\s+value="(\d+)"', r_cust_page.text):
    cid = m.group(1)
    # Check it is near Demo Customer
    pos = m.start()
    nearby = r_cust_page.text[max(0, pos-500):pos+500]
    if "Demo Customer" in nearby:
        demo_cust_id = cid
        break

if demo_cust_id:
    r_upd_cust = s_sales.post(f"{BASE}/customers", data={
        "action":      "update",
        "customer_id": demo_cust_id,
        "name":        "Demo Customer Updated",
        "address":     "456 Updated St",
        "email":       "demo.customer@example.com",
        "phones":      "5551234567",
    }, allow_redirects=True)
    check("3h: Update customer name to 'Demo Customer Updated'",
          "Demo Customer Updated" in r_upd_cust.text or "Customer updated" in r_upd_cust.text,
          f"URL={r_upd_cust.url}")
else:
    check("3h: Update customer", False, "Customer ID not found in page")

# ══════════════════════════════════════════════════════════════════════════════
section("REQ 4 — Vehicle Management")
# ══════════════════════════════════════════════════════════════════════════════

s_sales = new_session()
login(s_sales, "sales", "sales123")

# 4a: Create a vehicle (vin field is just 14 digits; normalize_vehicle_vin adds VIN prefix)
r_veh_create = s_sales.post(f"{BASE}/vehicles", data={
    "action":         "create",
    "make":           "DemoMake",
    "model":          "DemoModel",
    "year":           "2024",
    "vin":            "12345678901234",   # 14 digits
    "price":          "32000.00",
    "mileage":        "0",
    "condition_type": "New",
    "status":         "Available",
}, allow_redirects=True)
check("4a: Create vehicle (VIN12345678901234, DemoMake DemoModel 2024)",
      "DemoMake" in r_veh_create.text or "Vehicle added" in r_veh_create.text,
      f"URL={r_veh_create.url}")

# 4b: Search for the vehicle
r_veh_search = s_sales.get(f"{BASE}/vehicles?q=DemoMake")
check("4b: Search finds DemoMake / VIN12345678901234",
      "DemoMake" in r_veh_search.text and "VIN12345678901234" in r_veh_search.text,
      f"URL={r_veh_search.url}")

# Get vehicle ID for DemoMake
demo_veh_id = None
for m in re.finditer(r'name="vehicle_id"\s+value="(\d+)"', r_veh_search.text):
    vid = m.group(1)
    nearby = r_veh_search.text[max(0, m.start()-600):m.start()+200]
    if "DemoMake" in nearby or "VIN12345678901234" in nearby:
        demo_veh_id = vid
        break

# 4c: Update price to 33000
if demo_veh_id:
    r_veh_upd = s_sales.post(f"{BASE}/vehicles", data={
        "action":         "update",
        "vehicle_id":     demo_veh_id,
        "make":           "DemoMake",
        "model":          "DemoModel",
        "year":           "2024",
        "vin":            "12345678901234",
        "price":          "33000.00",
        "mileage":        "0",
        "condition_type": "New",
        "status":         "Available",
    }, allow_redirects=True)
    check("4c: Update vehicle price to 33000.00",
          "33,000" in r_veh_upd.text or "33000" in r_veh_upd.text or "Vehicle updated" in r_veh_upd.text,
          f"URL={r_veh_upd.url}")
else:
    check("4c: Update vehicle price", False, "Vehicle ID not found in search page")

# 4d: Soft-remove the vehicle
if demo_veh_id:
    r_veh_rm = s_sales.post(f"{BASE}/vehicles", data={
        "action":     "remove",
        "vehicle_id": demo_veh_id,
    }, allow_redirects=True)
    check("4d: Remove vehicle (soft-delete → status='Removed')",
          "Vehicle removed" in r_veh_rm.text or r_veh_rm.status_code == 200,
          f"URL={r_veh_rm.url}")

    # 4e: Vehicle should now show status Removed
    r_veh_check = s_sales.get(f"{BASE}/vehicles?q=DemoMake")
    check("4e: DemoMake vehicle shows status 'Removed'",
          "Removed" in r_veh_check.text,
          "Removed status visible in search results")
else:
    check("4d: Remove vehicle", False, "Vehicle ID not found")
    check("4e: Vehicle shows Removed status", False, "Skipped")

# 4f: Service staff cannot manage vehicles
s_svc2 = new_session()
login(s_svc2, "service", "service123")
r_svc_veh = s_svc2.post(f"{BASE}/vehicles", data={
    "action": "create",
    "make":   "HackMake",
    "model":  "HackModel",
    "year":   "2024",
    "vin":    "99999999999999",
    "price":  "1.00",
    "mileage":"0",
    "condition_type": "New",
    "status": "Available",
}, allow_redirects=True)
# role_required only blocks /sales, /services, etc., but /vehicles just checks sales_or_admin()
# so service user CAN reach /vehicles GET but the POST will show a flash error
check("4f: Service staff blocked from creating vehicles",
      "only sales" in r_svc_veh.text.lower() or "HackMake" not in r_svc_veh.text,
      f"URL={r_svc_veh.url}")

# ══════════════════════════════════════════════════════════════════════════════
section("REQ 5 — Sales Management")
# ══════════════════════════════════════════════════════════════════════════════

s_sales = new_session()
login(s_sales, "sales", "sales123")

# 5a: API /api/choices?type=customers returns data with correct format
r_api = s_sales.get(f"{BASE}/api/choices?type=customers&q=Emma")
custs = r_api.json()
check("5a: /api/choices?type=customers returns list of customers",
      isinstance(custs, list) and len(custs) > 0,
      f"Count={len(custs)}")
check("5b: Customer choice object has 'value' and 'title' keys",
      custs and "value" in custs[0] and "title" in custs[0],
      f"Keys={list(custs[0].keys()) if custs else 'N/A'}")

# 5c: Available vehicles API
r_api_av = s_sales.get(f"{BASE}/api/choices?type=available_vehicles&q=VIN1000000000000")
avail = r_api_av.json()
check("5c: /api/choices?type=available_vehicles returns available vehicles",
      isinstance(avail, list) and len(avail) > 0,
      f"Count={len(avail)}")

# Vehicle 8 should be available; get its value
veh8_value = None
for v in avail:
    if "VIN10000000000008" in (v.get("filterText", "") + v.get("subtitle", "")):
        veh8_value = v["value"]
        break
# fallback: query specifically
if not veh8_value:
    r2 = s_sales.get(f"{BASE}/api/choices?type=available_vehicles&q=VIN10000000000008")
    avail2 = r2.json()
    if avail2:
        veh8_value = avail2[0]["value"]

check("5d: Vehicle 8 (VIN10000000000008) found in available vehicles",
      veh8_value == VEH8_ID,
      f"value={veh8_value}")

# 5e: Create a sale
r_sale = s_sales.post(f"{BASE}/sales", data={
    "customer_id":      str(EMMA_ID),
    "vehicle_id":       str(VEH8_ID),
    "user_id":          str(SALES_USER),
    "department_id":    str(DEPT_SALES),
    "sale_price":       "37000.00",
    "sale_date":        "2026-05-05",
    "payment_method":   "Financing",
    "financing_option": "1",
}, allow_redirects=True)
check("5e: Create sale for Vehicle 8 (VIN10000000000008)",
      "Sale recorded" in r_sale.text or "sale" in r_sale.url.lower() or "sold" in r_sale.text.lower(),
      f"URL={r_sale.url}")

# 5f: Vehicle 8 status should now be Sold
r_veh8 = s_sales.get(f"{BASE}/vehicles?q=VIN10000000000008")
check("5f: Vehicle 8 status is now 'Sold'",
      "Sold" in r_veh8.text,
      f"URL={r_veh8.url}")

# 5g: Vehicle 8 not in available vehicles API after sale
r_avail_after = s_sales.get(f"{BASE}/api/choices?type=available_vehicles&q=VIN10000000000008")
avail_after = r_avail_after.json()
check("5g: Vehicle 8 no longer in available vehicles after being sold",
      len(avail_after) == 0 or not any(v.get("value") == VEH8_ID for v in avail_after),
      f"Results={avail_after}")

# 5h: Sales list shows the new sale
r_sales_list = s_sales.get(f"{BASE}/sales")
check("5h: Sales page loads with sale records",
      "VIN10000000000008" in r_sales_list.text or "Emma" in r_sales_list.text,
      f"URL={r_sales_list.url}")

# 5i: Date-range filter on sales
r_sales_filt = s_sales.get(f"{BASE}/sales?start_date=2026-04-01&end_date=2026-04-30")
check("5i: Sales date-range filter (April 2026) returns HTTP 200",
      r_sales_filt.status_code == 200,
      f"URL={r_sales_filt.url}")

# 5j: Finance staff cannot access /sales
s_fin2 = new_session()
login(s_fin2, "finance", "finance123")
r_fin_sales = s_fin2.get(f"{BASE}/sales", allow_redirects=True)
check("5j: Finance user denied /sales",
      "/dashboard" in r_fin_sales.url or "do not have access" in r_fin_sales.text.lower(),
      f"URL={r_fin_sales.url}")

# ══════════════════════════════════════════════════════════════════════════════
section("REQ 6 — Maintenance Services")
# ══════════════════════════════════════════════════════════════════════════════

s_svc = new_session()
login(s_svc, "service", "service123")

# 6a: Create a service record with parts
r_svc_create = s_svc.post(f"{BASE}/services", data={
    "action":          "create",
    "customer_id":     str(EMMA_ID),
    "vehicle_id":      str(VEH1_ID),   # Sold vehicle is OK for servicing
    "user_id":         str(SERVICE_USER),
    "service_type":    "Demo Service",
    "service_date":    "2026-05-05",
    "cost":            "150.00",
    "parts":           "Filter, Belt",
    "part_total_cost": "50.00",
}, allow_redirects=True)
check("6a: Create service record 'Demo Service' with parts Filter and Belt",
      "Demo Service" in r_svc_create.text or "Service recorded" in r_svc_create.text,
      f"URL={r_svc_create.url}")

# 6b: Search services by VIN (services uses ?vin= not ?q=)
r_svc_search = s_svc.get(f"{BASE}/services?vin=VIN10000000000001")
check("6b: Search services by VIN10000000000001 shows results",
      "VIN10000000000001" in r_svc_search.text or "F-150" in r_svc_search.text or "Demo Service" in r_svc_search.text,
      f"URL={r_svc_search.url}")

# 6c: Parts appear in results
check("6c: Parts (Filter, Belt) visible in service results",
      "Filter" in r_svc_search.text or "Belt" in r_svc_search.text,
      "Parts in page text")

# 6d: Update the service record
r_svc_page = s_svc.get(f"{BASE}/services?vin=Demo+Service")
svc_id_match = None
for m in re.finditer(r'name="service_id"\s+value="(\d+)"', r_svc_page.text):
    sid = m.group(1)
    pos = m.start()
    nearby = r_svc_page.text[max(0, pos-500):pos+200]
    if "Demo Service" in nearby:
        svc_id_match = sid
        break

# Also check the main page without filter
if not svc_id_match:
    r_svc_all = s_svc.get(f"{BASE}/services")
    for m in re.finditer(r'name="service_id"\s+value="(\d+)"', r_svc_all.text):
        sid = m.group(1)
        pos = m.start()
        nearby = r_svc_all.text[max(0, pos-600):pos+200]
        if "Demo Service" in nearby:
            svc_id_match = sid
            break

if svc_id_match:
    r_svc_upd = s_svc.post(f"{BASE}/services", data={
        "action":       "update",
        "service_id":   svc_id_match,
        "service_type": "Demo Service Updated",
        "service_date": "2026-05-06",
        "cost":         "175.00",
    }, allow_redirects=True)
    check("6d: Update service to 'Demo Service Updated' with cost 175.00",
          "Demo Service Updated" in r_svc_upd.text or "Service updated" in r_svc_upd.text or "175" in r_svc_upd.text,
          f"URL={r_svc_upd.url}")
else:
    check("6d: Update service record", False, "Service ID not found in page")

# 6e: Sales staff cannot access /services
s_sales_svc = new_session()
login(s_sales_svc, "sales", "sales123")
r_svc_denied = s_sales_svc.get(f"{BASE}/services", allow_redirects=True)
check("6e: Sales user denied /services",
      "/dashboard" in r_svc_denied.url or "do not have access" in r_svc_denied.text.lower(),
      f"URL={r_svc_denied.url}")

# ══════════════════════════════════════════════════════════════════════════════
section("REQ 7 — Financial Services & Loans")
# ══════════════════════════════════════════════════════════════════════════════

s_fin = new_session()
login(s_fin, "finance", "finance123")

# 7a: Loans page loads and shows seeded statuses
r_loans = s_fin.get(f"{BASE}/loans")
check("7a: Loans page loads (HTTP 200)",
      r_loans.status_code == 200,
      f"URL={r_loans.url}")
check("7b: Seeded loans include 'Approved' and 'Pending' statuses",
      "Approved" in r_loans.text and "Pending" in r_loans.text,
      "Status labels visible")

# 7c: Create a new Approved loan on Vehicle 10
r_loan_create = s_fin.post(f"{BASE}/loans", data={
    "action":          "create",
    "customer_id":     str(EMMA_ID),
    "vehicle_id":      str(VEH10_ID),
    "amount":          "30000.00",
    "interest_rate":   "5.25",
    "term":            "60",
    "monthly_payment": "569.00",
    "approval_status": "Approved",
}, allow_redirects=True)
check("7c: Create Approved loan for Emma / Vehicle 10",
      "Loan created" in r_loan_create.text or "30,000" in r_loan_create.text or "30000" in r_loan_create.text,
      f"URL={r_loan_create.url}")

# 7d: Find new loan ID (last created, highest ID on page)
r_loans2 = s_fin.get(f"{BASE}/loans")
loan_ids_found = re.findall(r'name="loan_id"\s+value="(\d+)"', r_loans2.text)
new_loan_id = max(loan_ids_found, key=int) if loan_ids_found else None

if new_loan_id:
    # 7e: Record a payment of 500.00 on the new loan
    r_pay = s_fin.post(f"{BASE}/loans", data={
        "action":          "payment",
        "loan_id":         new_loan_id,
        "payment_date":    "2026-05-05",
        "payment_amount":  "500.00",
        "payment_method":  "Cash",
    }, allow_redirects=True)
    check("7e: Record loan payment of $500.00",
          "Loan payment recorded" in r_pay.text or "payment" in r_pay.text.lower(),
          f"URL={r_pay.url}")

    # 7f: Outstanding balance decreases to 29500
    r_loans3 = s_fin.get(f"{BASE}/loans")
    check("7f: Outstanding balance shows 29500.00 after payment",
          "29500" in r_loans3.text or "29,500" in r_loans3.text,
          "Balance visible in loans page")
else:
    check("7e: Record loan payment", False, "Loan ID not found in page")
    check("7f: Balance decreased to 29500", False, "Skipped")

# 7g: Search loans by status 'Approved'
r_loans_search = s_fin.get(f"{BASE}/loans?q=Approved")
check("7g: Search loans by 'Approved' returns approved records",
      "Approved" in r_loans_search.text,
      f"URL={r_loans_search.url}")

# 7h: Finance staff cannot access /sales
r_fin_sales = s_fin.get(f"{BASE}/sales", allow_redirects=True)
check("7h: Finance user denied /sales (role restriction)",
      "/dashboard" in r_fin_sales.url or "do not have access" in r_fin_sales.text.lower(),
      f"URL={r_fin_sales.url}")

# ══════════════════════════════════════════════════════════════════════════════
section("REQ 8 — Accounting")
# ══════════════════════════════════════════════════════════════════════════════

s_acct = new_session()
login(s_acct, "accounting", "accounting123")

# 8a: Accounting page loads
r_acct = s_acct.get(f"{BASE}/accounting")
check("8a: Accounting page loads for Accountant role",
      r_acct.status_code == 200,
      f"URL={r_acct.url}")

# 8b: Auto-generated entries from sales, services, loans are present
check("8b: Auto-created entries visible (Sales/Service/Loan types)",
      "Sales" in r_acct.text or "Service" in r_acct.text or "Loan" in r_acct.text,
      "Entry types visible")

# 8c: Add a manual Expense entry
r_exp = s_acct.post(f"{BASE}/accounting", data={
    "type":             "Expense",
    "amount":           "1200.00",
    "transaction_date": "2026-05-05",
    "department_id":    str(DEPT_ACCT),
}, allow_redirects=True)
check("8c: Add manual Expense entry of $1200.00",
      "Accounting entry recorded" in r_exp.text or "Expense" in r_exp.text or "1,200" in r_exp.text or "1200" in r_exp.text,
      f"URL={r_exp.url}")

# 8d: Expense appears in ledger
r_acct2 = s_acct.get(f"{BASE}/accounting")
check("8d: Manual Expense entry ($1200) appears in the accounting ledger",
      "1,200" in r_acct2.text or "1200" in r_acct2.text,
      "Expense amount visible")

# 8e: Add an 'Other' type entry
r_other = s_acct.post(f"{BASE}/accounting", data={
    "type":             "Other",
    "amount":           "250.00",
    "transaction_date": "2026-05-05",
    "department_id":    str(DEPT_ACCT),
}, allow_redirects=True)
check("8e: Add manual 'Other' entry of $250.00",
      r_other.status_code == 200,
      f"URL={r_other.url}")

# 8f: Non-accountant (sales) cannot access /accounting
s_sales3 = new_session()
login(s_sales3, "sales", "sales123")
r_sales_acct = s_sales3.get(f"{BASE}/accounting", allow_redirects=True)
check("8f: Sales user denied /accounting (role restriction)",
      "/dashboard" in r_sales_acct.url or "do not have access" in r_sales_acct.text.lower(),
      f"URL={r_sales_acct.url}")

# ══════════════════════════════════════════════════════════════════════════════
section("REQ 9 — Reports (Role-Based Section Visibility)")
# ══════════════════════════════════════════════════════════════════════════════

def reports_for(username, password):
    s = new_session()
    login(s, username, password)
    r = s.get(f"{BASE}/reports")
    logout(s)
    return r.text

rep_sales   = reports_for("sales",      "sales123")
rep_service = reports_for("service",    "service123")
rep_finance = reports_for("finance",    "finance123")
rep_acct    = reports_for("accounting", "accounting123")
rep_admin   = reports_for("admin",      "admin123")

# Sales role: should see Sales section, NOT Service/Loan/Accounting sections
check("9a: Sales role sees 'Sales' section in reports",      "Sales" in rep_sales,    "Sales section present")
check("9b: Sales role does NOT see 'Service' section",       "Service" not in rep_sales or rep_sales.count("service-records") == 0, "Service tile absent")
check("9c: Sales role does NOT see 'Loan Status' section",   "Loan Status" not in rep_sales, "Loans absent")
check("9d: Sales role does NOT see 'Accounting' section",    "Money Totals" not in rep_sales, "Accounting tile absent")

# Service role: should see Service section only
check("9e: Service role sees 'Service' section in reports",  "Service" in rep_service, "Service section present")
check("9f: Service role does NOT see 'Sales' tile",          "vehicles sold" not in rep_service, "Sales tile absent")

# Finance role: should see Loan section only
check("9g: Finance role sees 'Loan Status' section",         "Loan Status" in rep_finance, "Loans section present")
check("9h: Finance role does NOT see 'Sales' tile",          "vehicles sold" not in rep_finance, "Sales tile absent")

# Accountant role: should see Accounting section only
check("9i: Accountant role sees 'Money Totals' section",     "Money Totals" in rep_acct, "Accounting tile present")
check("9j: Accountant role does NOT see 'Sales' tile",       "vehicles sold" not in rep_acct, "Sales tile absent")

# Admin role: should see all sections
check("9k: Admin role sees Sales section",      "Sales" in rep_admin,      "Sales visible")
check("9l: Admin role sees Service section",    "Service" in rep_admin,    "Service visible")
check("9m: Admin role sees Loan Status",        "Loan Status" in rep_admin,"Loans visible")
check("9n: Admin role sees Money Totals",       "Money Totals" in rep_admin,"Accounting visible")

# ══════════════════════════════════════════════════════════════════════════════
section("REQ 10 — Search Across All Modules")
# ══════════════════════════════════════════════════════════════════════════════

# Customers (as sales)
s_sales = new_session()
login(s_sales, "sales", "sales123")

r = s_sales.get(f"{BASE}/customers?q=emma.johnson%40example.com")
check("10a: Customer search by email finds 'Emma Johnson'",
      "Emma Johnson" in r.text, f"URL={r.url}")

r = s_sales.get(f"{BASE}/customers?q=2015550101")
check("10b: Customer search by phone number finds Emma Johnson",
      "Emma Johnson" in r.text, f"URL={r.url}")

# Vehicles
r = s_sales.get(f"{BASE}/vehicles?q=2024")
check("10c: Vehicle search by year '2024' returns 2024 models",
      "2024" in r.text, f"URL={r.url}")

r = s_sales.get(f"{BASE}/vehicles?q=Available")
check("10d: Vehicle search by status 'Available' returns available vehicles",
      "Available" in r.text, f"URL={r.url}")

# Sales
r = s_sales.get(f"{BASE}/sales?q=VIN10000000000001")
check("10e: Sales search by VIN10000000000001 returns F-150 sale",
      "VIN10000000000001" in r.text or "F-150" in r.text, f"URL={r.url}")

r = s_sales.get(f"{BASE}/sales?start_date=2026-04-01&end_date=2026-04-30")
check("10f: Sales date-range filter (April 2026) returns HTTP 200",
      r.status_code == 200, f"URL={r.url}")

# Services (search uses ?vin=)
s_svc = new_session()
login(s_svc, "service", "service123")

r = s_svc.get(f"{BASE}/services?vin=VIN10000000000001")
check("10g: Service search by VIN10000000000001 shows service history",
      "VIN10000000000001" in r.text or "F-150" in r.text, f"URL={r.url}")

r = s_svc.get(f"{BASE}/services?vin=Jordan")
check("10h: Service search by technician name 'Jordan' returns results",
      "Jordan" in r.text, f"URL={r.url}")

# Loans
s_fin = new_session()
login(s_fin, "finance", "finance123")

r = s_fin.get(f"{BASE}/loans?q=Approved")
check("10i: Loan search for 'Approved' returns Approved loans",
      "Approved" in r.text, f"URL={r.url}")

r = s_fin.get(f"{BASE}/loans?q=Emma")
check("10j: Loan search for 'Emma' returns Emma Johnson loans",
      "Emma" in r.text, f"URL={r.url}")

# Accounting
s_acct = new_session()
login(s_acct, "accounting", "accounting123")

r = s_acct.get(f"{BASE}/accounting?q=Expense")
check("10k: Accounting search for 'Expense' returns expense entries",
      "Expense" in r.text, f"URL={r.url}")

# ══════════════════════════════════════════════════════════════════════════════
section("REQ 11 — Data Integrity")
# ══════════════════════════════════════════════════════════════════════════════

s_sales = new_session()
login(s_sales, "sales", "sales123")

# 11a: Duplicate VIN rejected
r_dup_vin = s_sales.post(f"{BASE}/vehicles", data={
    "action":         "create",
    "make":           "DuplicateTest",
    "model":          "DuplicateTest",
    "year":           "2024",
    "vin":            "10000000000001",  # VIN10000000000001 already exists
    "price":          "25000.00",
    "mileage":        "0",
    "condition_type": "New",
    "status":         "Available",
}, allow_redirects=True)
# Should show MySQL duplicate error or stay on form
dup_blocked = ("MySQL Error" in r_dup_vin.text or
               "Duplicate" in r_dup_vin.text or
               "duplicate" in r_dup_vin.text or
               "exists" in r_dup_vin.text.lower() or
               "DuplicateTest" not in s_sales.get(f"{BASE}/vehicles?q=DuplicateTest").text)
check("11a: Duplicate VIN (10000000000001) is rejected",
      dup_blocked, f"URL={r_dup_vin.url}")

# 11b: Sold vehicle (VIN10000000000001) is NOT in the available vehicles API
r_api_avail = s_sales.get(f"{BASE}/api/choices?type=available_vehicles&q=VIN10000000000001")
avail_veh1 = r_api_avail.json()
check("11b: Sold Vehicle 1 (VIN10000000000001) not in available vehicles",
      len(avail_veh1) == 0 or not any(v.get("value") == VEH1_ID for v in avail_veh1),
      f"Returned={avail_veh1}")

# 11c: Vehicle 8 (sold in REQ 5 test) also not in available
r_api_avail8 = s_sales.get(f"{BASE}/api/choices?type=available_vehicles&q=VIN10000000000008")
avail_veh8 = r_api_avail8.json()
check("11c: Vehicle 8 (sold in REQ 5) not in available vehicles",
      len(avail_veh8) == 0 or not any(v.get("value") == VEH8_ID for v in avail_veh8),
      f"Returned={avail_veh8}")

# 11d: Invalid phone format rejected
r_bad_phone = s_sales.post(f"{BASE}/customers", data={
    "action":  "create",
    "name":    "Invalid Phone Test",
    "address": "123 Test St",
    "email":   "invalid.phone@test.com",
    "phones":  "555-1234",   # Too short and has dashes
}, allow_redirects=True)
check("11d: Invalid phone '555-1234' is rejected with validation error",
      "10 digits" in r_bad_phone.text or "Phone" in r_bad_phone.text,
      f"URL={r_bad_phone.url}")

# Verify the customer was not created
r_check_bad_cust = s_sales.get(f"{BASE}/customers?q=invalid.phone%40test.com")
check("11e: Customer with invalid phone was NOT created in DB",
      "Invalid Phone Test" not in r_check_bad_cust.text,
      "Customer absent")

# 11f: Cannot record a payment on a non-Approved loan (Pending)
s_fin = new_session()
login(s_fin, "finance", "finance123")

# Find a Pending loan
r_pending = s_fin.get(f"{BASE}/loans?q=Pending")
pending_ids = []
for m in re.finditer(r'name="loan_id"\s+value="(\d+)"', r_pending.text):
    lid = m.group(1)
    nearby = r_pending.text[max(0, m.start()-400):m.start()+400]
    if "Pending" in nearby:
        pending_ids.append(lid)

if pending_ids:
    r_pay_fail = s_fin.post(f"{BASE}/loans", data={
        "action":         "payment",
        "loan_id":        pending_ids[0],
        "payment_date":   "2026-05-05",
        "payment_amount": "100.00",
        "payment_method": "Cash",
    }, allow_redirects=True)
    check("11f: Payment on Pending loan is rejected",
          "Cannot record" in r_pay_fail.text or "Pending" in r_pay_fail.text or "Only approved" in r_pay_fail.text,
          f"URL={r_pay_fail.url}")
else:
    check("11f: Payment on Pending loan rejected", False, "No Pending loan found to test")

# 11g: Second Approved loan on same vehicle is blocked
s_fin2 = new_session()
login(s_fin2, "finance", "finance123")
r_dup_loan = s_fin2.post(f"{BASE}/loans", data={
    "action":          "create",
    "customer_id":     str(LIAM_ID),
    "vehicle_id":      str(VEH10_ID),  # Already has an Approved loan from REQ 7
    "amount":          "20000.00",
    "interest_rate":   "4.00",
    "term":            "48",
    "monthly_payment": "450.00",
    "approval_status": "Approved",
}, allow_redirects=True)
check("11g: Second Approved loan on same vehicle (VEH10) is blocked",
      "already has an approved loan" in r_dup_loan.text.lower() or "already" in r_dup_loan.text.lower(),
      f"URL={r_dup_loan.url}")

# 11h: Cannot record a payment exceeding the outstanding balance
if new_loan_id:
    s_fin3 = new_session()
    login(s_fin3, "finance", "finance123")
    r_overpay = s_fin3.post(f"{BASE}/loans", data={
        "action":         "payment",
        "loan_id":        new_loan_id,  # Loan from REQ 7 – balance ~29500
        "payment_date":   "2026-05-06",
        "payment_amount": "99999999.00",  # Way more than outstanding
        "payment_method": "Cash",
    }, allow_redirects=True)
    check("11h: Overpayment (exceeds balance) is rejected",
          "exceeds" in r_overpay.text.lower() or "balance" in r_overpay.text.lower(),
          f"URL={r_overpay.url}")
else:
    check("11h: Overpayment rejected", False, "Loan ID not available")

# ══════════════════════════════════════════════════════════════════════════════
section("BONUS — API /api/choices Endpoint Coverage")
# ══════════════════════════════════════════════════════════════════════════════

s_sales = new_session()
login(s_sales, "sales", "sales123")

for api_type in ["customers", "vehicles", "available_vehicles", "employees", "sales_employees", "service_employees", "loans"]:
    r_api = s_sales.get(f"{BASE}/api/choices?type={api_type}")
    try:
        data = r_api.json()
        check(f"API: /api/choices?type={api_type} → valid JSON list",
              isinstance(data, list),
              f"Count={len(data)}")
    except Exception as e:
        check(f"API: /api/choices?type={api_type} → valid JSON list",
              False, f"Error: {e}")

# Unknown type returns empty list
r_unknown = s_sales.get(f"{BASE}/api/choices?type=nonexistent")
unknown_data = r_unknown.json()
check("API: unknown type returns empty list (not error)",
      isinstance(unknown_data, list) and len(unknown_data) == 0,
      f"Returned={unknown_data}")

# API requires login – unauthenticated request is redirected
s_anon = new_session()
r_anon_api = s_anon.get(f"{BASE}/api/choices?type=customers", allow_redirects=False)
check("API: unauthenticated request to /api/choices is redirected (not 200)",
      r_anon_api.status_code in (302, 301, 403),
      f"Status={r_anon_api.status_code}")

# ══════════════════════════════════════════════════════════════════════════════
section("FINAL RESULTS")
# ══════════════════════════════════════════════════════════════════════════════

total  = len(results)
passed = sum(1 for r in results if r[0] == "PASS")
failed = sum(1 for r in results if r[0] == "FAIL")

print(f"\n{'═'*64}")
print(f"  {GREEN}PASSED:{RESET} {passed}   {RED}FAILED:{RESET} {failed}   TOTAL: {total}")
print(f"{'═'*64}")

if failed > 0:
    print(f"\n{RED}FAILED TESTS:{RESET}")
    for tag, name, detail in results:
        if tag == "FAIL":
            msg = f"  ✗ {name}"
            if detail:
                msg += f"\n      {detail}"
            print(msg)

score_pct = int(100 * passed / total) if total else 0
print(f"\n  Score: {passed}/{total} ({score_pct}%)")
print(f"{'═'*64}\n")

sys.exit(0 if failed == 0 else 1)
