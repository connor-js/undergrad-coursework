# app.py
import os
from flask import Flask
from blueprints.auth import auth_bp
from blueprints.dashboard import dashboard_bp
from blueprints.directory import directory_bp

app = Flask(__name__)
# Override via FLASK_SECRET_KEY env var in production; falls back to a per-process
# random key so sessions are not forgeable across restarts.
app.secret_key = os.environ.get('FLASK_SECRET_KEY') or os.urandom(32).hex()

# Register the blueprints
app.register_blueprint(auth_bp)
app.register_blueprint(dashboard_bp)
app.register_blueprint(directory_bp)

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=8000, debug=False)
