const express = require('express');
const router = express.Router();

const restify = require('express-restify-mongoose')

const isAdmin = req => {
  const roles = (req.user && req.user.roles) || [];
  return roles.indexOf('admin') !== -1;
}

const adminOnly = (req, res, next) => {
  if (isAdmin(req)) {
    return next();
  }
  return res.status(403).json({ message: 'Forbidden' });
}

// Credential material must never leave the server, even though it is
// accepted on create/update.
const stripCredentials = doc => {
  if (!doc || typeof doc !== 'object') {
    return doc;
  }
  const obj = typeof doc.toObject === 'function' ? doc.toObject() : doc;
  delete obj.salt;
  delete obj.hash;
  return obj;
}

const accountOutputFn = (req, res) => {
  if (!req.erm.result) {
    return res.sendStatus(req.erm.statusCode);
  }
  const result = Array.isArray(req.erm.result) ?
    req.erm.result.map(stripCredentials) : stripCredentials(req.erm.result);
  return res.status(req.erm.statusCode).json(result);
}

const Subscriber = require('../models/subscriber');
restify.serve(router, Subscriber, {
  prefix: '',
  version: '',
  idProperty: 'imsi'
});

const Profile = require('../models/profile');
restify.serve(router, Profile, {
  prefix: '',
  version: ''
});

const Account = require('../models/account');
restify.serve(router, Account, {
  prefix: '',
  version: '',
  idProperty: 'username',
  outputFn: accountOutputFn,
  contextFilter: (model, req, done) => {
    if (isAdmin(req)) {
      return done(model);
    }
    done(model.find({ username: (req.user && req.user.username) || null }));
  },
  preCreate: adminOnly,
  preDelete: (req, res, next) => {
    if (isAdmin(req) ||
        (req.user && req.params.id === req.user.username)) {
      return next();
    }
    return res.status(403).json({ message: 'Forbidden' });
  },
  preUpdate: (req, res, next) => {
    if (!isAdmin(req) && req.body) {
      delete req.body.roles;
    }
    next();
  }
});

module.exports = router;
